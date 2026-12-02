// do@Redlive

#include "registry.h"
#include "entity.h"
#include "components/transform_component.h"

namespace dodoe {

	Registry::Registry(Scene* scene) : scene_context(scene) { }

	Entity Registry::create() {
		return CreateEntityByScene_Help(scene_context, registry_.create());
	}

	void Registry::destroy(const Entity& entity) {
		const entt::entity handle = GetEntityHandle_Help(entity);
		registry_.destroy(handle);
		dirty_transform_set_.erase(handle);
	}

	bool Registry::valid(const Entity& entity) const {
		return registry_.valid(GetEntityHandle_Help(entity));
	}

	void Registry::markTransformDirty(const Entity& entity) {
		markTransformDirty(GetEntityHandle_Help(entity));
	}

	void Registry::markTransformDirty(const entt::entity entity) {
		if (!registry_.valid(entity) || !registry_.all_of<TransformComponent>(entity)) {
			return;
		}
		if (dirty_transform_set_.insert(entity).second) {
			dirty_transforms_.push_back(entity);
		}
	}

	void Registry::markAllTransformsDirty() {
		const auto view = registry_.view<TransformComponent>();
		for (const entt::entity entity : view) {
			markTransformDirty(entity);
		}
	}

	DynamicArray<Entity> Registry::dirtyTransformEntities() const {
		DynamicArray<Entity> entities;
		entities.reserve(dirty_transforms_.size());
		for (const entt::entity entity : dirty_transforms_) {
			if (registry_.valid(entity)) {
				entities.push_back(CreateEntityByScene_Help(scene_context, entity));
			}
		}
		return entities;
	}

} // dodoe