#include "dopch.h"

#include <gtest/gtest.h>

#include "core/EditorSession.h"
#include "core/commands/EditorCommand.h"
#include "core/document/DefaultScene.h"
#include "core/document/EditorDocumentModel.h"
#include "core/document/EditorDocumentSerializer.h"
#include "core/console/CommandRegistry.h"
#include "core/console/ExecutionRecorder.h"
#include "core/console/WorkflowTemplate.h"
#include "services/AssetFileOperations.h"

#include <algorithm>
#include <memory>
#include <chrono>
#include <filesystem>
#include <fstream>

namespace {

Scope<cakery::EditorSession> MakeNullSession() {
    auto session = create_scope<cakery::EditorSession>();
    cakery::RegisterBuiltinCommands(session->commands());
    return session;
}

TEST(CommandRegistry, UnknownCommandFails) {
    auto session = MakeNullSession();
    const CommandResult result =
        session->commands().executeStructured(*session, "definitely_not_a_command",
                                                  Json::object());
    EXPECT_FALSE(result.ok);
    EXPECT_NE(result.message.find("Unknown command"), String::npos);
}

TEST(CommandRegistry, ValidationRejectsMissingRequiredParameter) {
    auto session = MakeNullSession();
    const CommandResult result = session->commands().executeStructured(
        *session, "entity.create", Json::object());
    EXPECT_FALSE(result.ok);
    EXPECT_NE(result.message.find("Missing required parameter: name"), String::npos);
}

TEST(CommandRegistry, ValidationRejectsWrongType) {
    auto session = MakeNullSession();
    const CommandResult result =
        session->commands().executeStructured(*session, "entity.create",
                                                  Json{{"name", 123}});
    EXPECT_FALSE(result.ok);
    EXPECT_NE(result.message.find("Invalid type for parameter 'name'"), String::npos);
}

TEST(CommandRegistry, ValidationRejectsEnumMismatch) {
    auto session = MakeNullSession();
    const CommandResult result = session->commands().executeStructured(
        *session, "gizmo.setmode", Json{{"mode", "Sideways"}});
    EXPECT_FALSE(result.ok);
    EXPECT_NE(result.message.find("must be one of"), String::npos);
}

TEST(CommandRegistry, ValidArgsReachHandlerWithoutDocument) {
    auto session = MakeNullSession();
    const CommandResult result = session->commands().executeStructured(
        *session, "entity.create", Json{{"name", "Test"}});
    EXPECT_FALSE(result.ok);
    EXPECT_NE(result.message.find("Failed to create"), String::npos);

    const Json report = session->executionRecorder().toJSON(8, true, "user");
    ASSERT_TRUE(report.contains("records"));
    ASSERT_TRUE(report["records"].is_array());
    ASSERT_EQ(report["records"].size(), 1u);
    EXPECT_EQ(report["records"][0]["command"], "entity.create");
    EXPECT_EQ(report["records"][0]["author"], "user");
    EXPECT_FALSE(report["records"][0]["ok"]);
}

TEST(CommandRegistry, LineExecuteRecordsAsUserAuthor) {
    auto session = MakeNullSession();
    const CommandResult result = session->commands().execute(*session, "query.entities");
    EXPECT_FALSE(result.ok);
    EXPECT_NE(result.message.find("No active scene"), String::npos);
    const Json report = session->executionRecorder().toJSON(8, false, "user");
    ASSERT_EQ(report["records"].size(), 1u);
    EXPECT_EQ(report["records"][0]["command"], "query.entities");
}

TEST(CommandRegistry, ToolSchemaShape) {
    auto session = MakeNullSession();
    const Json tools = session->commands().toolSchema();
    ASSERT_TRUE(tools.is_array());
    EXPECT_FALSE(tools.empty());
    for (const auto& tool : tools) {
        ASSERT_TRUE(tool.contains("name") && tool["name"].is_string());
        ASSERT_TRUE(tool.contains("description"));
        ASSERT_TRUE(tool.contains("parameters"));
        EXPECT_EQ(tool["parameters"]["type"], "object");
    }
    bool hasEntityCreate = false;
    for (const auto& tool : tools) {
        if (tool["name"] == "entity.create") {
            hasEntityCreate = true;
            EXPECT_EQ(tool["parameters"]["required"],
                      Json::array({"name"}));
        }
    }
    EXPECT_TRUE(hasEntityCreate);
}

TEST(CommandRegistry, AiContextRecordsAiAuthor) {
    auto session = MakeNullSession();
    CommandContext context;
    context.author = "ai";
    const CommandResult result = session->commands().executeStructured(
        *session, "query.entities", Json::object(), context);
    EXPECT_FALSE(result.ok);
    const Json report = session->executionRecorder().toJSON(8, false, "ai");
    ASSERT_EQ(report["records"].size(), 1u);
    EXPECT_EQ(report["records"][0]["author"], "ai");
    const Json userReport = session->executionRecorder().toJSON(8, false, "user");
    EXPECT_EQ(userReport["records"].size(), 0u);
}

TEST(ExecutionRecorder, GraphJSONContainsNodesAndEdges) {
    ExecutionRecorder recorder;
    ExecutionRecord first;
    first.command = "entity.create";
    first.args = Json{{"name", "A"}};
    first.data = Json{{"uuid", "100"}};
    first.ok = true;
    first.author = "ai";
    first.mutating = true;
    recorder.record(std::move(first));
    ExecutionRecord second;
    second.command = "component.add";
    second.args = Json{{"uuid", "100"}, {"type", "Sprite"}};
    second.ok = true;
    second.author = "ai";
    second.mutating = true;
    recorder.record(std::move(second));

    const Json graph = recorder.toGraphJSON(16, true, "ai");
    ASSERT_TRUE(graph.contains("nodes"));
    EXPECT_GE(graph["nodes"].size(), 2u);
}

TEST(WorkflowTemplate, CaptureFiltersNonReplayablePrefixes) {
    Json records = Json::array();
    const auto addRecord = [&records](const String& command, const String& uuid) {
        Json record;
        record["command"] = command;
        record["args"] = Json{{"name", "A"}};
        record["ok"] = true;
        record["data"] = Json{{"uuid", uuid}};
        records.push_back(std::move(record));
    };
    addRecord("entity.create", "100");
    addRecord("query.entities", "");
    addRecord("workflow.list", "");
    addRecord("benchmark.run", "");
    addRecord("session.begin", "");
    addRecord("mcp.stop", "");
    addRecord("ai.begin_session", "");
    addRecord("component.add", "");

    const DynamicArray<WorkflowStep> steps = CaptureWorkflowSteps(records);
    ASSERT_EQ(steps.size(), 2u);
    EXPECT_EQ(steps[0].command, "entity.create");
    ASSERT_EQ(steps[0].produces.size(), 1u);
    EXPECT_EQ(steps[0].produces[0], "100");
    EXPECT_EQ(steps[1].command, "component.add");
}

TEST(WorkflowTemplate, LibraryRoundTripInMemory) {
    WorkflowLibrary library;
    DynamicArray<WorkflowStep> steps;
    WorkflowStep step;
    step.command = "entity.create";
    step.args = Json{{"name", "A"}};
    step.produces.push_back("100");
    steps.push_back(std::move(step));

    library.setStoragePath({});
    library.store("roundtrip", std::move(steps));
    EXPECT_TRUE(library.contains("roundtrip"));
    const auto* stored = library.find("roundtrip");
    ASSERT_NE(stored, nullptr);
    ASSERT_EQ(stored->size(), 1u);
    EXPECT_EQ((*stored)[0].command, "entity.create");
    EXPECT_EQ((*stored)[0].args["name"], "A");

    const DynamicArray<String> names = library.names();
    EXPECT_TRUE(std::find(names.begin(), names.end(), "roundtrip") != names.end());
}

TEST(EditorDocument, FullWidthUuidsSurviveSceneSyncAndSaveRoundTrip) {
    cakery::EditorDocumentModel model;
    const UInt64 parent = model.createEntity("Parent", 0x8000000000000001ull);
    const UInt64 child = model.createEntity("Child", 0xffffffffffffffffull);
    ASSERT_TRUE(model.reparentEntity(child, parent));
    const Json snapshot = cakery::EditorDocumentSerializer::toJson(model.document());
    for (const auto& input : {snapshot, Json::parse(snapshot.dump())}) {
        cakery::EditorDocument restored;
        ASSERT_TRUE(cakery::EditorDocumentSerializer::fromJson(input, restored));
        ASSERT_EQ(restored.entities.size(), 2u);
        EXPECT_EQ(restored.entities[0].uuid, parent);
        EXPECT_EQ(restored.entities[1].uuid, child);
        EXPECT_EQ(restored.entities[1].parent, parent);
    }
}

TEST(EditorDocument, RejectsNegativeAndZeroEntityIdsAndNegativeParents) {
    auto document = cakery::makeDefaultScene("Test");
    const Json valid = cakery::EditorDocumentSerializer::toJson(document);
    for (const Int64 invalid : {-1ll, 0ll}) {
        Json input = valid;
        input["m_entities"][0]["m_uuid"] = invalid;
        cakery::EditorDocument restored;
        EXPECT_FALSE(cakery::EditorDocumentSerializer::fromJson(input, restored));
    }
    Json input = valid;
    input["m_entities"][0]["m_parent"] = -1;
    cakery::EditorDocument restored;
    EXPECT_FALSE(cakery::EditorDocumentSerializer::fromJson(input, restored));
}

TEST(EditorDocument, DefaultScenesContainUsableCameras) {
    for (bool orthographic : {false, true}) {
        const auto document = cakery::makeDefaultScene("Main", orthographic);
        cakery::EditorDocument restored;
        ASSERT_TRUE(cakery::EditorDocumentSerializer::fromJson(
            cakery::EditorDocumentSerializer::toJson(document), restored));
        ASSERT_FALSE(restored.entities.empty());
        bool foundCamera = false;
        for (const auto& component : restored.entities.front().nativeComponents) {
            if (component.typeName != "CameraComponent") continue;
            foundCamera = true;
            EXPECT_EQ(component.value["type"], orthographic ? 2 : 1);
            EXPECT_GT(component.value["far_plane"].get<double>(), component.value["near_plane"].get<double>());
        }
        EXPECT_TRUE(foundCamera);
    }
}

TEST(EditorDocument, ManagedComponentAddUndoRedoPreservesFieldsAndNativeComponents) {
    cakery::EditorDocumentModel model;
    const UInt64 uuid = model.createEntity("Object", 42);
    const auto nativeCount = model.findEntity(uuid)->nativeComponents.size();
    const Json fields = {{"Speed", 2.5}, {"Enabled", true}};
    cakery::AddComponentCommand add(uuid, {"Game.Movement", fields}, true);
    ASSERT_TRUE(add.execute(model));
    EXPECT_EQ(model.findEntity(uuid)->nativeComponents.size(), nativeCount);
    ASSERT_EQ(model.findEntity(uuid)->managedComponents.size(), 1u);
    EXPECT_EQ(model.findEntity(uuid)->managedComponents[0].value, fields);
    cakery::AddComponentCommand duplicate(uuid, {"Game.Movement", fields}, true);
    EXPECT_FALSE(duplicate.execute(model));
    add.revert(model);
    EXPECT_TRUE(model.findEntity(uuid)->managedComponents.empty());
    ASSERT_TRUE(add.execute(model));
    cakery::EditorDocument restored;
    ASSERT_TRUE(cakery::EditorDocumentSerializer::fromJson(
        cakery::EditorDocumentSerializer::toJson(model.document()), restored));
    ASSERT_EQ(restored.entities[0].managedComponents.size(), 1u);
    EXPECT_EQ(restored.entities[0].managedComponents[0].value, fields);
}

struct TemporaryAssetDirectory {
    std::filesystem::path path = std::filesystem::temp_directory_path()
        / ("cakery-assets-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    TemporaryAssetDirectory() { std::filesystem::create_directories(path); }
    ~TemporaryAssetDirectory() {
        std::error_code ec;
        std::filesystem::remove_all(path, ec);
    }
};

TEST(AssetFileOperations, CaseOnlyFolderRenamePreservesChildrenAndMetadata) {
    TemporaryAssetDirectory temporary;
    const auto source = temporary.path / "Textures";
    const auto destination = temporary.path / "textures";
    std::filesystem::create_directory(source);
    std::ofstream(source / "image.png") << "image-data";
    std::ofstream(source / "image.png.meta") << "child-guid";
    std::ofstream(cakery::AssetFileOperations::metaPath(source)) << "folder-guid";
    ASSERT_EQ(cakery::AssetFileOperations::moveFile(source, destination), cakery::AssetFileResult::Ok);
    EXPECT_TRUE(std::filesystem::exists(destination / "image.png"));
    EXPECT_TRUE(std::filesystem::exists(destination / "image.png.meta"));
    std::ifstream metadata(cakery::AssetFileOperations::metaPath(destination));
    std::string guid;
    metadata >> guid;
    EXPECT_EQ(guid, "folder-guid");
    bool correctCase = false;
    for (const auto& entry : std::filesystem::directory_iterator(temporary.path)) {
        if (entry.path().filename().string() == "textures") correctCase = true;
        EXPECT_EQ(entry.path().filename().string().find(".rename-"), std::string::npos);
    }
    EXPECT_TRUE(correctCase);
}

TEST(AssetFileOperations, CaseOnlyFileRenamePreservesGuid) {
    TemporaryAssetDirectory temporary;
    const auto source = temporary.path / "Image.png";
    const auto destination = temporary.path / "image.png";
    std::ofstream(source) << "pixels";
    std::ofstream(cakery::AssetFileOperations::metaPath(source)) << "asset-guid";
    ASSERT_EQ(cakery::AssetFileOperations::moveFile(source, destination), cakery::AssetFileResult::Ok);
    std::ifstream metadata(cakery::AssetFileOperations::metaPath(destination));
    std::string guid;
    metadata >> guid;
    EXPECT_EQ(guid, "asset-guid");
}

TEST(AssetFileOperations, RenameRejectsExistingDestinationWithoutChangingSource) {
    TemporaryAssetDirectory temporary;
    const auto source = temporary.path / "source.png";
    const auto destination = temporary.path / "occupied.png";
    std::ofstream(source) << "source";
    std::ofstream(destination) << "destination";
    std::ofstream(cakery::AssetFileOperations::metaPath(source)) << "source-guid";
    EXPECT_EQ(cakery::AssetFileOperations::moveFile(source, destination), cakery::AssetFileResult::DestinationExists);
    std::ifstream original(source);
    std::string value;
    original >> value;
    EXPECT_EQ(value, "source");
    EXPECT_TRUE(std::filesystem::exists(cakery::AssetFileOperations::metaPath(source)));
}

TEST(EditorSession, StartScenePersistsRelativePathAndKeepsProjectMetadata) {
    TemporaryAssetDirectory temporary;
    const auto scenes = temporary.path / "Assets" / "Scenes";
    std::filesystem::create_directories(scenes / "Levels");
    const auto scene = scenes / "Levels" / "Main.doscn";
    ASSERT_TRUE(cakery::EditorDocumentSerializer::save(cakery::EditorDocument{"Main", {}}, scene));
    const auto projectFile = temporary.path / "Test.doproj";
    const Json project = {{"Project", {{"Name", "Test"}, {"AssetDirectory", "Assets"},
        {"StartSceneName", ""}, {"CustomSetting", 42}}}, {"Extra", "preserved"}};
    std::ofstream(projectFile) << project.dump();
    auto session = MakeNullSession();
    ASSERT_TRUE(session->openProject({temporary.path.string(), projectFile.string()}));
    ASSERT_TRUE(session->setStartScene(scene.string()));
    Json saved;
    std::ifstream(projectFile) >> saved;
    EXPECT_EQ(saved["Project"]["StartSceneName"], "Levels/Main");
    EXPECT_EQ(saved["Project"]["CustomSetting"], 42);
    EXPECT_EQ(saved["Extra"], "preserved");
    EXPECT_EQ(std::filesystem::path(session->startScenePath()).lexically_normal(), scene.lexically_normal());
    const auto outside = temporary.path / "Outside.doscn";
    ASSERT_TRUE(cakery::EditorDocumentSerializer::save(cakery::EditorDocument{"Outside", {}}, outside));
    EXPECT_FALSE(session->setStartScene(outside.string()));
    EXPECT_EQ(std::filesystem::path(session->startScenePath()).lexically_normal(), scene.lexically_normal());
}

} // namespace
