# Showcase 生存游戏与脚本编写指南

本项目使用自研 GreenCake 接口。这里记录本次直接查看引擎源码后确认的写法，以及类《吸血鬼幸存者》原型的接入方式。游戏逻辑位于 `Assets/Scripts`，命名空间为 `Showcase`。

## 接入游戏

1. 在 Showcase 中准备一个干净的 2D 场景，创建空对象 `Survival Game`。
2. 只给这个空对象挂载 `Showcase.SurvivalGame`。它会创建玩家、敌人、子弹、掉落物和边界，状态及升级选项输出到日志。
3. 场景没有相机时，脚本创建默认正交相机。如果已有相机，请只保留一个启用的正交相机，并移除它的其他运动脚本，特别是用于 3D 环绕展示的 `ShowcaseCamera`。
4. 刷新编辑器的脚本列表后进入游戏模式，点击游戏视图使其接收键盘输入。

本次提供脚本和本文档；现有场景没有自动挂载入口。`Test2D` 原有的两个展示精灵仍属于原场景，建议使用干净场景避免遮挡。`PlayerController` 由入口创建并初始化，不需要单独挂载；其运动由入口调用 `Tick`，不是独立 `Update`。

| 操作 | 按键 |
| --- | --- |
| 移动 | WASD 或方向键；斜向速度归一化 |
| 攻击 | 自动瞄准最近敌人并发射弹丸 |
| 升级 | 数字键 1、2、3 选择一项 |
| 暂停 / 继续 | Esc |
| 重开 | 暂停、死亡或胜利后按 R |

默认存活目标为 10 分钟。普通、快速、重型敌人逐步加入，精英每 30 秒尝试出现。击败敌人掉落绿色经验，靠近后自动吸附；升级时暂停模拟，保留溢出经验，足够时连续出现下一次选择。受到接触伤害后有 0.65 秒保护期和闪烁反馈。光环升级会周期性伤害附近敌人。

## 文件职责

| 文件 | 职责 |
| --- | --- |
| `Assets/Scripts/Survival/SurvivalGame.cs` | 唯一入口、状态、输入、相机、边界、显示对象池及清理 |
| `Assets/Scripts/Survival/SurvivalGame.Combat.cs` | 敌潮、追击、接触伤害、自动射击、弹丸命中、光环、经验 |
| `Assets/Scripts/Survival/SurvivalGame.Upgrades.cs` | 经验阈值、互不重复的三选一、属性上限及连续升级 |
| `Assets/Scripts/PlayerController.cs` | 玩家属性、归一化移动、边界、生命和受伤保护 |
| `Assets/Scripts/Survival/SurvivalHud.cs` | 暂时只向日志报告生命、击杀、升级、暂停和结算状态 |

三个 `SurvivalGame` 文件通过 `partial` 组成同一个组件。敌人、弹丸和经验是该组件持有的普通 C# 数据，不需要逐个挂载行为脚本。

## 可调参数

以下字段均在 `SurvivalGame` 上，进入游戏时会限制到合理范围。

| 字段 | 默认值 | 用途 |
| --- | --- | --- |
| `runDuration` | 600 | 一局目标秒数，范围 30–3600 |
| `arenaRadius` | 160 | 玩家方形活动区域的半边长，范围 80–1000 |
| `cameraZoom` | 4.5 | 正交缩放，范围 2–12；越大显示范围越小 |
| `spawnAspectRatio` | 2.4 | 用于计算屏外出生距离的视口宽高比上界，范围 1–6 |
| `maxEnemies` | 180 | 同时存活敌人上限，范围 10–500 |
| `maxProjectiles` | 160 | 同时存活弹丸上限，范围 8–400 |
| `maxPickups` | 250 | 掉落物上限，范围 10–500；达到上限时将经验并入最近掉落物 |
| `randomSeed` | 0 | 0 为随机；非零固定随机序列，方便对比相同输入下的表现 |

原生正交相机使用窗口实际宽高比，公开 C# 接口没有窗口尺寸查询。本脚本用显式上界计算出生环；宽高比超过 2.4 的窗口，应相应增大 `spawnAspectRatio`。不同帧率或输入会影响随机调用顺序，因此固定种子并不等同于完整回放。

玩家基础值在 `PlayerController` 的字段和 `ResetRun()` 中：速度 18、生命 100、伤害 12、攻击间隔 0.55 秒、吸附范围 7。重开会创建新玩家，清空上一局强化。

## 本项目脚本的正确写法

### 组件和生命周期

```csharp
namespace Showcase;

using GreenCake;

public class ExampleBehaviour : CakeBehaviour
{
    public float speed = 10f;

    public override void Start()
    {
        var body = GetOrAddComponent<SpriteRendererComponent>();
        body.Color = Color.White;
        Transform.Scale = new Vector3f(2f, 2f, 1f);
    }

    public override void Update()
    {
        Vector3f position = Transform.Position;
        position.x += speed * Time.DeltaTime;
        Transform.Position = position;
    }
}
```

- 基类是 `CakeBehaviour`，生命周期使用 `public override`。没有 `MonoBehaviour`、`UnityEngine` 或 Unity 的输入与物理调用。
- 对象使用 `GameObject.Create` / `GameObject.Destroy`，组件使用 `AddComponent<T>` / `GetComponent<T>`。`Transform`、`GameObject` 的大小写与这里一致。
- `AddComponent` 会排队等待 `Awake`；不要假定该调用返回时初始化已经执行。需要立即使用的数据，通过显式初始化方法设置。本原型采用 `ResetRun()`。
- Inspector 可调值优先使用公开实例字段；运行状态通过属性和私有字段保护。字段处理代码在 `ScriptHub.Fields.cs` 中。
- 进入菜单、暂停和结束时，应统一挡住模拟。这里所有计时、移动和伤害都由入口驱动，避免各脚本更新顺序导致多走一帧。
- `Destroy` 是延后处理的。逻辑集合要立即移除对象，不能靠 `OnDestroy` 的执行时机决定本帧是否仍可命中。
- `OnDestroy` 清理自己拥有的对象、输入映射和 UI。场景卸载时 `Scene.IsLoaded` 已变为 false，不再访问可能已删除的原生实体。
- 不要依赖静态敌人列表跨局保存状态。本原型只有入口去重引用，并在销毁时清除。

### 坐标和可见性

- 2D 玩法使用 XY 平面，向上是 `+Y`。向量类型为 `Vector2f` / `Vector3f`，分量是小写 `x/y/z`。
- 修改 `Transform.Position` 时先取出值、修改分量，再将完整向量写回。
- 动态创建基础图形使用 `SpriteRendererComponent`，不指定贴图时原生渲染器提交纯色方块，大小使用 `Transform.Scale`。
- `RectRendererComponent` / `LineRendererComponent` / `CircleRendererComponent` 已在 `script_glue.cpp` 的 `NativeComponents` 注册列表中，可通过 `AddComponent` 动态添加；`Rect.Thickness` / `Circle.Thickness` 大于 0 时渲染描边，`LineRenderer` 从实体位置沿 `Direction` 延伸 `Length`。新组件仍应同时检查注册列表和 `HasComponent<T>()`。
- 当前 `GameObject.ActiveSelf` 只更新托管行为状态，没有同步原生可见性。因此池中精灵同时设置 `Transform.Scale = (0,0,1)`；复用时恢复大小、颜色、位置与旋转。回收不再读取渲染组件，并检查对象仍在场景中且拥有 Transform；池中无效对象会被丢弃。
- `SpriteRendererComponent` 可用 `Sprite`、`Color`、`Pivot`、`Depth`。替换为美术资源时，应同步调整碰撞半径；加载使用 `Resources.Load<Sprite>`，路径参考项目已有脚本并相对资源目录。
- 新相机默认是正交类型。`Zoom` 对应可见半高度 `180 / Zoom`。复用相机时，入口在正常销毁时恢复位置、缩放和背景色。

### 输入

先调用 `RegisterActionMap` 和 `RegisterAction`，再用 `BindKey` 或 `BindKey2D` 绑定。读取时使用完整名称，例如 `ShowcaseSurvival/Move`。连续移动用 `GetActionVector2`；菜单选择用 `WasActionPressed`，防止长按在同一流程中连续触发。销毁时使用 `UnregisterActionMap`。

### UI（当前阶段暂不接入）

本次玩法验证不创建 `UIDocument`、`UIPanel` 或 `UILabel`。`SurvivalHud` 保留为轻量日志 presenter，升级选项、暂停、死亡和胜利状态会写入引擎日志。当前 `UIDocument.Create<T>` 和 `Find<T>` 都通过默认 `Activator.CreateInstance` 调用构造函数，而 UI 类型的构造函数为 internal；后续接入前需要处理这个反射访问问题，不能只切换到 Find。

### 战斗与扩展

- 弹丸使用线段与圆的相交检测，沿飞行方向找最早命中目标；可检测单帧跨过敌人的情况。
- 每颗弹丸记住已经命中的敌人，穿透不会对同一敌人重复扣血。
- 升级池按上限筛选，三项抽取后从池中移除，避免重复选项。添加升级时同时修改枚举、候选条件、显示文本和应用逻辑。
- 新敌人类型集中修改 `SpawnEnemy`；新武器在 `TickWeapons` 下实现，沿用统一 delta 和状态控制。
- 视觉对象在局内共用池，托管战斗记录仍按生成创建。不要在每帧加载资源或扫描整个场景。
- 目前碰撞检测为弹丸对敌人的线性扫描，适合默认上限。继续扩大数量时，先做空间分桶，再增加上限。

## 源码参考

以下路径相对仓库根目录：

- `engine/src/scriptcore/Source/GameObject/Behaviour.cs`：生命周期和组件访问。
- `engine/src/scriptcore/Source/GameObject/GameObject.cs`：对象管理、ActiveSelf 行为。
- `engine/src/scriptcore/Source/World/ComponentManager.cs`：动态组件与 Awake 队列。
- `engine/src/scriptcore/Source/Scene/Scene.cs`：更新、延后销毁、场景卸载。
- `engine/src/scriptcore/Source/Input/Input.cs`、`KeyCode.cs`：输入接口及键名。
- `engine/src/scriptcore/Source/UI`：后续 HUD 接入时使用的公开 UI 接口。
- `engine/src/runtime/function/world/components/camera_component.h`：相机默认值。
- `engine/src/runtime/function/script/script_glue.cpp`：脚本能够动态添加、查询的原生组件注册列表。
- `engine/src/runtime/function/world/systems/camera_system.cpp`、`sprite_renderer_system.cpp`：相机投影与纯色精灵实际行为。
- `engine/src/runtime/function/ui/ui_label.cpp`、`ui_manager.cpp`、`ui_layout_loader.cpp`：字形限制、根节点、布局格式。
- `engine/template/NativeComponentsFile.mustache`、`engine/src/metaparser/parser/generator/script_binding_generator.cpp`：原生组件属性生成规则。

## 验证与接入检查

本次对 Showcase 的 8 个 C# 文件进行了 Roslyn 语法解析，未发现语法错误，并核对了使用到的 GreenCake 接口与原生实现。尚未在引擎内试玩，运行表现和性能需在场景接入后检查。

建议按以下顺序验收：

1. 挂载一个入口后，确认玩家和相机可见；WASD 和方向键均正常，斜向没有加速；状态信息出现在引擎日志。
2. 等待敌人进入攻击范围，检查自动瞄准、死亡掉落和经验吸附；敌人接触玩家可扣血，保护时间内不会连续扣血。
3. 升级后计时和敌人停住；按住数字键不会跳过下一次选择；溢出经验保留。
4. 获取穿透、多发、光环等强化；确认穿透对同一敌人只伤害一次。
5. 暂停再继续，确认计时、弹丸寿命、敌潮和伤害都同步暂停。
6. 死亡后重开，确认生命、等级、经验和强化重置，旧敌人、弹丸与掉落物消失。
7. 将 `runDuration` 调为 30，确认存活到目标时间进入胜利状态，可重新开始。
8. 降低各数量上限检查掉落合并，再连续重开数次，确认没有重复输入和残留对象。
