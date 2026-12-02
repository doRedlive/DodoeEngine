# Runtime UI 框架设计与资产规范

本文定义 Dodoe 引擎运行时自定义 UI（`engine/src/runtime/function/ui/`）的完整框架方案、`.ui` 资产格式与 C# API 草案。目标是把它从当前的“可渲染骨架”推进为可用于游戏 HUD、菜单、弹窗和世界空间 UI 的成熟 retained-mode UI 框架。

## 一、背景

当前运行时 UI 已具备以下基础：

| 能力 | 位置 |
|---|---|
| UI 生命周期与帧更新 | `runtime/function/ui/ui_manager.cpp` |
| 元素树与锚点布局 | `runtime/function/ui/ui_element.cpp` |
| 基础控件 | `ui_panel`、`ui_image`、`ui_label`、`ui_button` |
| 布局容器 | `ui_stack_layout`、`ui_grid_layout` |
| JSON 布局加载 | `ui_layout_loader.cpp` |
| 输入路由 | `ui_input_router.cpp` |
| 渲染批次 | `ui_render_batch.cpp` |
| 实例化绘制 | `render_pipeline/passes/render_ui_pass.cpp` |
| 渲染特性注册 | `render_pipeline/render_feature/ui_feature.cpp` |
| 脚本入口 | `py_bindings_ui.cpp`、`script_glue.cpp`、`scriptcore/Source/UI/` |

但距离完整框架仍有明显缺口：

- 输入未接入：`UIManager::onMouse*` 没有调用方，按钮不响应。
- 文本未实现：`UILabel` 只输出单个 quad，没有字体图集与逐字排版。
- 无贴图入口：布局 JSON 与 C#/Python 都无法为 Image/Panel 指定纹理。
- 按钮缺默认视觉：`UIButton` 不创建 icon/label，也不绘制底板。
- 裁剪与九宫格未生效：`clip_rect` 未进 shader，`addNineSlice` 忽略 margins。
- 无分辨率适配：`UIManager` 持有 `WindowManager*` 但未使用。
- 缺少样式、主题、动画、页面路由、数据绑定与编辑器设计器。

本文的方案保留现有渲染链路，在此基础上补全为完整框架。

## 二、目标与设计原则

目标：

- 游戏 HUD、主菜单、设置页、弹窗、提示、世界空间 UI。
- 纯 GUI 应用（OnlyGUI 渲染管线）。
- 编辑器内可视化设计、预览、热重载。
- C# 为主、Python 为辅的脚本 API。

设计原则：

1. Retained mode：以文档 + 视觉树 + 样式 + 绑定为核心，不做 immediate UI。
2. 布局以 Flexbox 为主、锚点为辅，避免只依赖 RectTransform 式手调。
3. 内容、样式、逻辑分离：控件不写业务，数据通过 ViewModel 驱动。
4. 唯一输入通道：InputManager 统一泵入 UI，再决定是否消费。
5. 资产格式编辑器与运行时共用，避免两套数据。
6. 所有资源缺失、字体缺失、纹理缺失必须有 fallback，不允许静默消失。
7. 渲染保持批量实例化 quad，不因功能增加退化为逐控件 draw call。

## 三、总体架构

```text
Assets        .ui 文档 / .uis 样式 / 字体 / 主题 / UI Prefab
  |
Document      UIDocument：视觉树、Canvas、样式、绑定、生命周期
  |
Tree+Style    VisualElement 树 + 选择器 + 状态 + 继承
  |
Layout        Flex 布局 + Anchor + 文本固有尺寸 + DPI/SafeArea
  |
Render        DrawList -> Batch -> UIPass（quad/九宫格/遮罩/SDF 文本）
  |
Input         Pointer/Keyboard/Gamepad -> 命中 -> 捕获 -> 冒泡
  |
Scripting     C# / Python 查询、绑定、事件、路由
  |
Editor        UI 设计器、预览、热重载
```

建议目录：

```text
engine/src/runtime/function/ui/
  core/       UIManager UIDocument VisualElement ScreenRouter
  layout/     LayoutEngine CanvasScaler UIFlexLayout
  style/      UIStyle StyleSheet Selector Theme
  content/    Panel Image Label Button Toggle Slider ScrollView
              TextField Dropdown ListView GridView Tabs Dialog ProgressBar
  text/       FontAsset FontAtlas TextShaper RichText
  render/     UIDrawList UIBatcher UIMask UIRenderer
  input/      UIEventSystem FocusManager Navigation
  binding/    BindingContext Observable Converter Command
  animation/  UITransition UISequence StateAnimator
  assets/     UIDocumentAsset StyleSheetAsset FontAsset UIPrefab
  script/     C# / Python 绑定
```

过渡期可以保留现有文件名，逐步迁移到上述结构，`UIManager` 作为稳定门面。

## 四、核心对象模型

| 对象 | 职责 |
|---|---|
| `UIManager` | 文档加载/卸载、输入泵、渲染批次、资源、性能统计、全局单例访问入口 |
| `UIDocument` | 一份 UI 文档：Canvas 设置、视觉树、样式表、绑定上下文、页面生命周期 |
| `VisualElement` | 所有控件基类：层级、布局、样式、状态、事件、可见性、z-index |
| `ContentElement` | 具体控件基类，承载类型属性 |
| `ScreenRouter` | 页面栈：Push/Pop/Replace/Modal、转场、返回历史 |
| `Canvas` | ScreenSpaceOverlay / ScreenSpaceCamera / WorldSpace 三种模式 |
| `BindingContext` | 文档级数据绑定上下文 |
| `FocusManager` | 键盘/游戏手柄焦点与导航 |

## 五、布局系统

完整布局同时支持两类场景：

1. 屏幕锚定：HUD 四角、拉伸填满、安全区。
2. 容器排版：列表、网格、工具栏、表单。

方案：

- 引入 Yoga（Flexbox）作为布局内核，支持 `flex-direction`、`flex-grow`、`flex-shrink`、`flex-basis`、`gap`、`justify`、`align`、`wrap`、`position: absolute`。
- `VisualElement` 保留 anchor + offset，用于屏幕锚定；容器内部使用 Flex。
- 两阶段布局：Measure（计算固有尺寸，含文本）与 Arrange（写入最终位置/尺寸）。
- 脏标记与增量布局，避免全树重算。
- CanvasScaler：参考分辨率、ScaleWithScreenSize、matchWidthOrHeight、DPI、SafeArea。
- 列表虚拟化：ListView/GridView 只创建可视区域元素。

布局属性统一使用 `UILayout`，见第十七节。

## 六、样式系统

采用 USS 风格的选择器和主题令牌：

```text
type       Button
id         #pauseButton
class      .primary / .danger
state      :hover / :pressed / :disabled / :checked / :focused
theme      @theme.button.bg
```

样式内容：

- 背景：纯色、贴图、九宫格、渐变。
- 边框、圆角、阴影、描边。
- padding/margin、宽高、min/max、flex 属性。
- 字体、字号、颜色、对齐、行距、换行、省略。
- 状态过渡：hover 淡入、按下缩放。
- 继承与覆盖：主题 -> 文档 -> 元素 -> 内联。

样式来源：

- `.uis` 样式表：类 CSS 文本，适合主题和复用。
- `.ui` 内联 `style`：适合单点覆盖。
- 主题资产：提供命名令牌与默认值。

## 七、文本系统

完整文本是 UI 框架的硬门槛，方案如下：

- FreeType 字形加载 + HarfBuzz 文本整形，至少覆盖拉丁与中文。
- MSDF 或动态 SDF 图集，保证任意缩放清晰。
- 字体回退链：中英混排、缺字回退、图标字体。
- 支持：自动换行、省略号、对齐、行距、字距、富文本（颜色/图标/粗体）。
- 文本固有尺寸参与 Flex Measure。
- 本地化切换时重排、按语言选择字体。
- 内置默认字体，保证不配置也能显示。

`UILabel` 从单 quad 改为逐 glyph 生成 quad，进入统一 DrawList。

## 八、渲染系统

在现有 `UIRenderBatch -> UIPass` 基础上扩展为 `UIDrawList -> UIBatcher -> UIPass`：

- 按纹理、裁剪、材质合批，减少 draw call。
- 图集统一：图片、字体、图标。
- 遮罩：
  - 矩形/圆角裁剪：shader discard 或 scissor。
  - ScrollView/Mask 嵌套裁剪：stencil。
- 九宫格：CPU 拆 9 quad 或 shader 实现。
- 边框、圆角、阴影、渐变、填充（Horizontal/Vertical/Radial）。
- 无纹理纯色分支：必须提供 1x1 白纹理 fallback 或 `UseTexture` 标志。
- 世界空间 UI：跟随相机，支持 billboard、遮挡、深度。
- 多 Canvas 排序：文档 depth -> 元素层级 -> z-index。
- Overdraw 统计与脏矩形优化。

## 九、输入、事件与导航

- InputManager 每帧把指针、按键、滚轮、触摸交给 UIEventSystem，在 World 更新前处理。
- 事件类型：
  - PointerEnter/Exit/Down/Up/Move/Click/DoubleClick/Drag/Scroll
  - KeyDown/KeyUp/Submit/Cancel
  - Focus/Blur
  - ValueChanged/TextChanged/SelectionChanged
- 事件阶段：捕获、目标、冒泡；支持 `StopPropagation`。
- 捕获：按下后移出元素仍保持 pressed，释放时判断是否 click。
- 焦点管理：Tab 顺序、焦点环、焦点丢失恢复、手柄 D-pad 导航。
- `IsPointerOverUI` 与消费标志，阻止点击穿透到游戏世界。
- 拖拽：UI 内部拖拽、UI 与场景互拖（资产、物品）。

## 十、数据绑定（MVVM）

- `UIDocument.SetDataSource(viewModel)`。
- 轻量 `Observable<T>` 与 `ObservableList<T>`，风格与项目现有 `Signal` 一致。
- 单向绑定为主，表单类支持双向。
- 列表绑定：`ItemsSource` + 模板 + 增量更新。
- 命令绑定：按钮点击 -> `ICommand`。
- 类型化绑定（C# 编译期）与反射绑定（动态/脚本）并存。

数据流：

```text
Gameplay State -> ViewModel(Observable) -> Binding -> VisualElement
UI Event -> Command -> Gameplay Service -> State
```

## 十一、页面与生命周期

- `ScreenRouter`：Push / Pop / Replace / Modal / Toast。
- 页面状态：Loading / Active / Covered / Hidden / Destroyed。
- 异步加载、缓存、对象池复用。
- 转场动画：淡入淡出、滑动、缩放。
- 防重复打开、返回栈、ESC/手柄返回统一处理。

## 十二、资产与编辑器

| 资产 | 内容 |
|---|---|
| `.ui` | 视觉树 + 样式引用 + 绑定声明 + Canvas 设置 |
| `.uis` | 样式表 |
| `.uitheme` | 主题令牌与默认样式 |
| Font | TTF/OTF + 图集设置 |
| `.uiprefab` | 可复用 UI 片段 |

编辑器能力：

- 层级树、属性面板、Canvas 预览。
- 拖拽创建控件、对齐辅助线、锚点编辑。
- 样式实时预览、主题切换。
- 事件/绑定可视化配置。
- 保存后运行时热重载。
- UI 资产在 Project 面板中可预览。

## 十三、脚本 API 总览

- C# 为主入口，Python 提供同等能力的精简接口。
- 文档级 API：加载、卸载、查询、绑定、显隐、路由。
- 元素级 API：属性、样式、类、事件、子节点。
- 控件 API：Button、Label、Image、ScrollView、ListView 等。
- 绑定 API：Observable、Command、List 绑定。
- 动画 API：过渡、序列、状态动画。
- 诊断 API：UI 统计、树查看、事件日志。

详细草案见第十九节。

## 十四、动画、本地化、无障碍、性能与测试

动画：

- 属性动画：位置、大小、颜色、透明度。
- 状态过渡：hover/pressed/focused。
- 页面转场：淡入淡出、滑动、缩放。
- 序列与时间线，支持 easing。

本地化：

- 文本键引用，运行时切换语言。
- 字体按语言回退。
- 支持 RTL 的基础布局镜像。

无障碍：

- 语义角色、可读标签、键盘导航。
- 焦点顺序与可见焦点环。

性能：

- 布局脏标记、增量重排。
- DrawList 合批、图集、九宫格。
- 列表虚拟化、对象池。
- UI 统计：元素数、批次、draw call、overdraw。

测试：

- 布局数学、命中测试、事件冒泡、绑定更新。
- 快照测试与典型 HUD 回归场景。

## 十五、成熟后的使用范式

### 15.1 与 Unity 的关系

| 维度 | Unity UGUI | Unity UI Toolkit | 本方案 |
|---|---|---|---|
| 核心 | Canvas + RectTransform + 组件 | UIDocument + VisualElement | UIDocument + VisualElement |
| 布局 | 锚点/手动 | Flexbox | Flexbox + 锚点 |
| 样式 | Inspector + Prefab | USS 选择器 | `.uis` 选择器 + 主题 |
| 渲染模式 | Overlay/Camera/World | 主要屏幕空间 | 三种 Canvas 模式 |
| 数据绑定 | 手写为主 | 部分支持 | 内建 MVVM |
| 编写方式 | 编辑器拖拽 | 编辑器 + UXML/USS | 编辑器 + `.ui`/`.uis` |
| 适用 | 游戏 HUD | 编辑器/复杂 UI | 两者都覆盖 |

结论：使用体验更接近 UI Toolkit，Canvas 渲染模式对应 UGUI。

### 15.2 工作流

1. 美术/策划在设计器中搭 `.ui`，绑定主题与样式。
2. 程序写 ViewModel 与 Command，通过 `SetDataSource` 挂载。
3. 游戏逻辑只改数据，UI 自动刷新；按钮只发命令，不直接操作节点。
4. 页面通过 `ScreenRouter` 管理，转场、缓存、返回栈统一。
5. 复杂控件直接复用框架控件，不重复手搓。

### 15.3 典型场景

- HUD：生命值、弹药、任务提示、交互提示。
- 菜单：主菜单、暂停、设置、存档。
- 弹窗：确认框、奖励结算、错误提示。
- 列表：背包、商店、任务列表、排行榜。
- 世界空间：头顶血条、伤害数字、交互图标。

## 十六、实施路线

| 阶段 | 内容 | 验收 |
|---|---|---|
| A. 核心 | VisualElement/UIDocument/UIManager、Flex 布局、DrawList/Batch、输入泵 | 能显示并交互基础方块和按钮 |
| B. 内容 | 文本（FreeType/HarfBuzz/SDF）、Image、Panel、Button、九宫格、裁剪 | 中英文 HUD 正常显示 |
| C. 控件 | ScrollView、Toggle、Slider、TextField、Dropdown、ListView/GridView、Tabs、Dialog | 常见界面无需手搓 |
| D. 样式 | `.uis` 选择器、状态、主题、继承、过渡、动画 | 换主题、hover/press 过渡正常 |
| E. 文档/绑定 | ScreenRouter、MVVM、列表绑定、命令、异步加载缓存 | 数据改 UI 自动更新，页面可路由 |
| F. 资产/编辑器 | `.ui`/`.uis`/字体/主题资产、UI 设计器、预览、热重载 | 策划可在编辑器内完成界面 |
| G. 工程化 | 本地化、无障碍、DPI/SafeArea、世界空间、性能分析、自动化测试 | 多语言、移动端、性能达标 |

## 十七、`.ui` 资产格式规范

### 17.1 顶层结构

```json
{
  "$schema": "dodoe.ui/1",
  "version": 1,
  "name": "HUD",
  "canvas": {},
  "theme": "Assets/UI/Themes/dark.uitheme",
  "styles": [],
  "fonts": {},
  "viewModel": "Game.UI.HudViewModel",
  "templates": {},
  "localization": {},
  "root": {}
}
```

| 字段 | 类型 | 必填 | 说明 |
|---|---|---|---|
| `$schema` | string | 否 | 固定 `dodoe.ui/1` |
| `version` | int | 是 | 资产版本，当前 1 |
| `name` | string | 是 | 文档名，用于查找与日志 |
| `canvas` | object | 是 | Canvas 设置 |
| `theme` | AssetRef | 否 | 主题资产 |
| `styles` | AssetRef[] | 否 | 样式表列表，按顺序应用 |
| `fonts` | map | 否 | 命名字体，如 `default` |
| `viewModel` | string | 否 | 绑定的 ViewModel 类型全名 |
| `templates` | map | 否 | 内联模板 |
| `localization` | object | 否 | 本地化配置 |
| `metadata` | object | 否 | 作者、描述等编辑器信息 |
| `root` | UINode | 是 | 视觉树根 |

### 17.2 Canvas

| 字段 | 类型 | 默认 | 说明 |
|---|---|---|---|
| `mode` | string | ScreenSpaceOverlay | Overlay / ScreenSpaceCamera / WorldSpace |
| `referenceResolution` | [number, number] | [1920, 1080] | 参考分辨率 |
| `scaleMode` | string | ScaleWithScreenSize | ConstantPixelSize / ScaleWithScreenSize / ConstantPhysicalSize |
| `matchWidthOrHeight` | number | 0.5 | 0 偏宽，1 偏高 |
| `sortingOrder` | int | 0 | 文档排序 |
| `pixelPerfect` | bool | false | 像素对齐 |
| `safeArea` | bool | true | 适配刘海/圆角 |
| `camera` | AssetRef 或 EntityRef | null | ScreenSpaceCamera/WorldSpace 使用 |
| `planeDistance` | number | 10 | WorldSpace 距离 |
| `worldScale` | number | 0.01 | 像素到世界单位 |

### 17.3 UINode

| 字段 | 类型 | 说明 |
|---|---|---|
| `type` | string | 控件类型，必填 |
| `id` | string | 唯一 id，供查询与样式 |
| `name` | string | 编辑器显示名 |
| `classes` | string[] | 样式类 |
| `layout` | UILayout | 布局 |
| `style` | UIStyle | 内联样式 |
| `states` | map | 状态样式，如 hover/pressed |
| `transitions` | UITransition | 过渡 |
| `props` | map | 类型专属属性 |
| `bindings` | map | 属性绑定 |
| `events` | map | 事件处理方法 |
| `template` | string | 内联模板名 |
| `prefab` | AssetRef | 外部 UI Prefab |
| `visible` | bool | 默认可见性 |
| `enabled` | bool | 默认可交互 |
| `zIndex` | int | 渲染层级 |
| `design` | object | 编辑器专用数据，运行时忽略 |
| `children` | UINode[] | 子节点 |

支持的 `type`：

`Panel`、`Image`、`Label`、`Button`、`ProgressBar`、`ScrollView`、`Toggle`、`Slider`、`TextField`、`Dropdown`、`ListView`、`GridView`、`Tabs`、`Dialog`、`Tooltip`、`StackLayout`、`GridLayout`、`FlexLayout`、`Spacer`。

### 17.4 UILayout

| 字段 | 类型 | 说明 |
|---|---|---|
| `anchor` | [minX, minY, maxX, maxY] | 0..1 锚点 |
| `pivot` | [x, y] | 0..1 轴心 |
| `position` | [x, y] 或 string | 相对位置或 `relative`/`absolute` |
| `left` `top` `right` `bottom` | number | 绝对定位偏移 |
| `size` | [w, h] | 宽高 |
| `width` `height` | number | 单边尺寸 |
| `minWidth` `maxWidth` `minHeight` `maxHeight` | number | 尺寸约束 |
| `margin` | number 或 [l,t,r,b] | 外边距 |
| `padding` | number 或 [l,t,r,b] | 内边距 |
| `flexDirection` | string | row / column / row-reverse / column-reverse |
| `flexGrow` | number | 扩展比例 |
| `flexShrink` | number | 收缩比例 |
| `flexBasis` | number 或 `auto` | 主轴基础尺寸 |
| `justifyContent` | string | flex-start / center / flex-end / space-between / space-around / space-evenly |
| `alignItems` `alignSelf` | string | flex-start / center / flex-end / stretch / baseline |
| `flexWrap` | string | nowrap / wrap / wrap-reverse |
| `gap` | number 或 [row, column] | 间距 |
| `aspectRatio` | number | 宽高比 |
| `display` | string | flex / none |
| `overflow` | string | visible / hidden / scroll |

### 17.5 UIStyle

| 字段 | 类型 | 说明 |
|---|---|---|
| `backgroundColor` | color | 背景色 |
| `backgroundImage` | AssetRef | 背景图 |
| `backgroundFit` | string | stretch / contain / cover / tile |
| `nineSlice` | number 或 [l,t,r,b] | 九宫格边距 |
| `borderWidth` | number 或 [l,t,r,b] | 边框宽度 |
| `borderColor` | color | 边框颜色 |
| `borderRadius` | number 或 [tl,tr,br,bl] | 圆角 |
| `shadow` | object | offsetX/offsetY/blur/color |
| `color` | color | 文本色 |
| `opacity` | number | 0..1 |
| `tint` | color | 贴图着色 |
| `font` | AssetRef | 字体 |
| `fontSize` | number | 字号 |
| `fontWeight` | number | 字重 |
| `fontStyle` | string | normal / italic |
| `letterSpacing` | number | 字距 |
| `lineHeight` | number | 行高 |
| `textAlign` | string | left/center/right/justify |
| `verticalAlign` | string | top/middle/bottom |
| `whiteSpace` | string | normal / nowrap |
| `textOverflow` | string | clip / ellipsis / wrap |
| `transform` | object | translate/scale/rotate |
| `mask` | string | none / rect / rounded |
| `pointerEvents` | string | auto / none |
| `cursor` | string | default / pointer / text / resize |

颜色支持 `#RRGGBB`、`#RRGGBBAA`、`[r,g,b,a]`（0..1）。

### 17.6 Props 按控件类型

| 控件 | props |
|---|---|
| `Panel` | 无（使用 style） |
| `Image` | `texture`、`uvRect`、`tint`、`preserveAspect`、`fillMethod`、`fillAmount`、`flipH`、`flipV` |
| `Label` | `text`、`font`、`fontSize`、`color`、`alignment`、`wrap`、`richText` |
| `Button` | `text`、`icon`、`interactable`、`preset` |
| `ProgressBar` | `min`、`max`、`value`、`direction` |
| `ScrollView` | `horizontal`、`vertical`、`scrollbar`、`wheelSpeed`、`elasticity` |
| `Toggle` | `isOn`、`group`、`label` |
| `Slider` | `min`、`max`、`value`、`step`、`direction` |
| `TextField` | `text`、`placeholder`、`multiline`、`maxLength`、`password`、`readOnly` |
| `Dropdown` | `options`、`selectedIndex` |
| `ListView` | `itemTemplate`、`itemsSource`、`spacing`、`virtualization` |
| `GridView` | `itemTemplate`、`itemsSource`、`columns`、`cellSize`、`spacing` |
| `Tabs` | `tabs`、`selectedIndex`、`position` |
| `Dialog` | `title`、`modal`、`buttons` |
| `Tooltip` | `text`、`placement`、`delay` |

### 17.7 Binding

字符串简写表示属性路径：

```json
"bindings": { "text": "HealthText" }
```

完整写法：

```json
"bindings": {
  "text": { "path": "Health", "mode": "OneWay", "converter": "IntToText", "fallback": "-" },
  "value": { "path": "Volume", "mode": "TwoWay" },
  "visible": { "path": "IsPaused", "mode": "OneWay" },
  "onClick": { "command": "TogglePause" },
  "items": { "path": "Inventory.Items", "template": "ItemRow" }
}
```

| 字段 | 说明 |
|---|---|
| `path` | ViewModel 属性路径 |
| `mode` | OneWay / TwoWay / OneTime / OneWayToSource |
| `converter` | 转换器名 |
| `fallback` | 源为空时的回退值 |
| `command` | 绑定到 ICommand |
| `template` | 列表项模板名 |

### 17.8 Events

事件值为方法名或对象：

```json
"events": {
  "click": "OnPauseClicked",
  "pointerEnter": { "handler": "OnHover", "passEvent": true }
}
```

支持事件：

`pointerEnter`、`pointerLeave`、`pointerDown`、`pointerUp`、`pointerMove`、`click`、`doubleClick`、`contextMenu`、`dragStart`、`drag`、`dragEnd`、`drop`、`scroll`、`keyDown`、`keyUp`、`submit`、`cancel`、`focus`、`blur`、`valueChanged`、`textChanged`、`textSubmitted`、`selectionChanged`、`toggleChanged`。

### 17.9 AssetRef、本地化与模板

AssetRef 支持字符串简写：

```json
"texture": "Assets/UI/Art/avatar.png"
```

或完整对象：

```json
"texture": { "asset": "Assets/UI/Art/avatar.png", "assetId": "uuid", "atlas": "Assets/UI/Atlas/common.atlas", "sprite": "avatar" }
```

解析顺序：`assetId` -> `asset` -> `atlas` + `sprite`。找不到时使用 fallback，并在 Console 报告。

本地化文本：

```json
"text": { "loc": "hud.pause" }
```

或以 `@` 开头的字符串简写。

模板：

```json
"templates": {
  "ItemRow": { "type": "Panel", "children": [] }
}
```

节点引用模板并覆盖属性：

```json
{ "template": "ItemRow", "props": { "text": "..." } }
```

### 17.10 校验规则

- `type` 必须已注册。
- `id` 在文档内唯一。
- `template`/`prefab` 必须可解析。
- `asset` 缺失只警告，不阻止加载。
- 绑定路径在设置 DataSource 后解析，失败写 Console。
- `version` 高于运行时支持时拒绝加载并报错。

### 17.11 示例

完整示例见 [samples/hud.ui](samples/hud.ui)。

## 十八、`.uis` 样式格式

类 CSS 文本，支持类型、类、id 与状态选择器：

```css
.hud-root {
  background-color: transparent;
}

.card {
  background-color: #21222c;
  border-radius: 8px;
  padding: 12px;
  border-width: 1px;
  border-color: #3a3d4d;
}

Button {
  background-color: #2d2f3a;
  color: #f8f8f2;
  padding: 8px 12px;
  border-radius: 6px;
}

Button.primary {
  background-color: #4fbf8b;
  color: #10131a;
}

Button:hover {
  background-color: #3b3e4d;
}

Button:pressed {
  background-color: #24252e;
  transform: scale(0.96);
}

Button:disabled {
  opacity: 0.4;
}

#pauseButton {
  width: 48px;
  height: 48px;
}

Label.caption {
  color: #a0a4b8;
  font-size: 14px;
}
```

优先级：内联 `style` > id > 类 > 类型 > 主题默认。状态样式在基础样式之后应用。

完整示例见 [samples/hud.uis](samples/hud.uis)。

## 十九、C# API 草案

命名空间沿用现有脚本命名：

```text
GreenCake.UI
GreenCake.UI.Events
GreenCake.UI.Binding
GreenCake.UI.Animation
GreenCake.UI.Assets
```

### 19.1 UIManager

```csharp
public static class UIManager
{
    public static IReadOnlyList<UIDocument> Documents { get; }
    public static bool IsPointerOverUI { get; }

    public static UIDocument LoadDocument(string path);
    public static Task<UIDocument> LoadDocumentAsync(string path, CancellationToken cancellationToken = default);
    public static void UnloadDocument(UIDocument document);
    public static UIDocument GetDocument(string name);
    public static void UnloadAll();
}
```

### 19.2 UIDocument

```csharp
public sealed class UIDocument : IDisposable
{
    public string Name { get; }
    public VisualElement Root { get; }
    public bool IsVisible { get; }
    public int SortingOrder { get; set; }
    public BindingContext Bindings { get; }
    public object DataSource { get; }

    public void SetDataSource(object viewModel);
    public void Show();
    public void Hide();
    public void Dispose();

    public T Query<T>(string selector) where T : VisualElement;
    public IReadOnlyList<T> QueryAll<T>(string selector) where T : VisualElement;

    public event Action Shown;
    public event Action Hidden;
    public event Action Disposed;
}
```

选择器支持 `Type`、`#id`、`.class`、`Type.class`、`#id .child`，与 `.uis` 规则一致。

### 19.3 VisualElement

```csharp
public class VisualElement
{
    public string Id { get; set; }
    public string Name { get; set; }
    public bool Visible { get; set; }
    public bool Enabled { get; set; }
    public float Opacity { get; set; }
    public int ZIndex { get; set; }

    public VisualElement Parent { get; }
    public IReadOnlyList<VisualElement> Children { get; }
    public UIStyle Style { get; }
    public UILayout Layout { get; }

    public void Add(VisualElement child);
    public void Remove(VisualElement child);
    public void ClearChildren();
    public VisualElement Clone();

    public void AddClass(string className);
    public void RemoveClass(string className);
    public bool HasClass(string className);

    public T Query<T>(string selector) where T : VisualElement;
    public IReadOnlyList<T> QueryAll<T>(string selector) where T : VisualElement;

    public event Action<PointerEvent> PointerEnter;
    public event Action<PointerEvent> PointerLeave;
    public event Action<PointerEvent> PointerDown;
    public event Action<PointerEvent> PointerUp;
    public event Action<PointerEvent> Click;
    public event Action<ScrollEvent> Scroll;
    public event Action<KeyEvent> KeyDown;
    public event Action<KeyEvent> KeyUp;
    public event Action<FocusEvent> Focus;
    public event Action<FocusEvent> Blur;
}
```

### 19.4 UIStyle 与 UILayout

```csharp
public sealed class UIStyle
{
    public Color BackgroundColor { get; set; }
    public AssetRef BackgroundImage { get; set; }
    public Thickness NineSlice { get; set; }
    public Color BorderColor { get; set; }
    public Thickness BorderWidth { get; set; }
    public Thickness BorderRadius { get; set; }
    public Color Color { get; set; }
    public float Opacity { get; set; }
    public AssetRef Font { get; set; }
    public float FontSize { get; set; }
    public TextAnchor TextAlign { get; set; }
}

public sealed class UILayout
{
    public Vector4 Anchor { get; set; }
    public Vector2 Pivot { get; set; }
    public Vector2 Position { get; set; }
    public Vector2 Size { get; set; }
    public Vector4 Margin { get; set; }
    public Vector4 Padding { get; set; }
    public FlexDirection FlexDirection { get; set; }
    public float FlexGrow { get; set; }
    public float FlexShrink { get; set; }
    public float FlexBasis { get; set; }
    public JustifyContent JustifyContent { get; set; }
    public AlignItems AlignItems { get; set; }
}
```

### 19.5 基础控件

```csharp
public class Panel : VisualElement
{
    public Color BackgroundColor { get; set; }
    public AssetRef BackgroundImage { get; set; }
    public Thickness NineSlice { get; set; }
    public bool ClipChildren { get; set; }
}

public class Image : VisualElement
{
    public AssetRef Texture { get; set; }
    public Rect UVRect { get; set; }
    public Color Tint { get; set; }
    public bool PreserveAspect { get; set; }
    public FillMethod FillMethod { get; set; }
    public float FillAmount { get; set; }
}

public class Label : VisualElement
{
    public string Text { get; set; }
    public AssetRef Font { get; set; }
    public int FontSize { get; set; }
    public Color Color { get; set; }
    public TextAnchor Alignment { get; set; }
    public bool Wrap { get; set; }
}

public class Button : VisualElement
{
    public string Text { get; set; }
    public AssetRef Icon { get; set; }
    public bool Interactable { get; set; }
    public event Action OnClick;
}

public class ProgressBar : VisualElement
{
    public float Min { get; set; }
    public float Max { get; set; }
    public float Value { get; set; }
}
```

### 19.6 交互控件

```csharp
public class ScrollView : VisualElement
{
    public bool Horizontal { get; set; }
    public bool Vertical { get; set; }
    public float ScrollX { get; set; }
    public float ScrollY { get; set; }
    public void ScrollTo(float x, float y, bool smooth = true);
}

public class Toggle : VisualElement
{
    public bool IsOn { get; set; }
    public event Action<bool> OnValueChanged;
}

public class Slider : VisualElement
{
    public float Min { get; set; }
    public float Max { get; set; }
    public float Value { get; set; }
    public float Step { get; set; }
    public event Action<float> OnValueChanged;
}

public class TextField : VisualElement
{
    public string Text { get; set; }
    public string Placeholder { get; set; }
    public bool Multiline { get; set; }
    public bool ReadOnly { get; set; }
    public bool Password { get; set; }
    public event Action<string> OnTextChanged;
    public event Action<string> OnSubmit;
}

public class Dropdown : VisualElement
{
    public IReadOnlyList<DropdownOption> Options { get; }
    public int SelectedIndex { get; set; }
    public event Action<int> OnValueChanged;
}

public class ListView<T> : VisualElement
{
    public IList<T> Items { get; set; }
    public Func<T, VisualElement> ItemTemplate { get; set; }
    public int SelectedIndex { get; set; }
    public event Action<int> OnSelectionChanged;
}

public class GridView<T> : ListView<T>
{
    public int Columns { get; set; }
    public Vector2 CellSize { get; set; }
}

public class Dialog : VisualElement
{
    public bool Modal { get; set; }
    public string Title { get; set; }
    public event Action OnConfirm;
    public event Action OnCancel;
}

public class Tooltip : VisualElement
{
    public string Text { get; set; }
    public Placement Placement { get; set; }
    public float Delay { get; set; }
}
```

### 19.7 绑定

```csharp
public enum BindingMode
{
    OneWay,
    TwoWay,
    OneTime,
    OneWayToSource
}

public sealed class Observable<T>
{
    public T Value { get; set; }
    public event Action<T> Changed;
}

public sealed class ObservableList<T> : IList<T>
{
    public event Action Changed;
}

public interface ICommand
{
    bool CanExecute(object parameter);
    void Execute(object parameter);
    event Action CanExecuteChanged;
}

public sealed class RelayCommand : ICommand
{
    public RelayCommand(Action<object> execute, Func<object, bool> canExecute = null);
}

public sealed class BindingContext
{
    public void SetSource(object source);
    public void Bind<T>(VisualElement target, string targetProperty, Observable<T> source,
        BindingMode mode = BindingMode.OneWay, Func<T, object> converter = null);
    public void BindCommand(VisualElement target, string eventName, ICommand command);
    public void BindList<T>(VisualElement target, ObservableList<T> source,
        Func<T, VisualElement> template);
}
```

### 19.8 事件

```csharp
public readonly struct PointerEvent
{
    public Vector2 Position { get; }
    public Vector2 Delta { get; }
    public int Button { get; }
    public bool IsPrimary { get; }
    public VisualElement Target { get; }
    public bool Handled { get; }
    public void StopPropagation();
}

public readonly struct KeyEvent
{
    public int KeyCode { get; }
    public bool Shift { get; }
    public bool Ctrl { get; }
    public bool Alt { get; }
    public bool Handled { get; }
    public void StopPropagation();
}

public readonly struct FocusEvent
{
    public VisualElement Target { get; }
    public bool IsFocused { get; }
}

public readonly struct ScrollEvent
{
    public Vector2 Delta { get; }
    public Vector2 Position { get; }
}
```

### 19.9 页面路由

```csharp
public static class UIScreens
{
    public static IReadOnlyList<UIDocument> Stack { get; }

    public static UIDocument Push(string path);
    public static void Pop();
    public static UIDocument Replace(string path);
    public static UIDocument Modal(string path);
    public static void CloseAll();
}
```

### 19.10 动画

```csharp
public enum Easing
{
    Linear,
    EaseIn,
    EaseOut,
    EaseInOut
}

public sealed class UITransition
{
    public void Play();
    public void Reverse();
    public void Stop();
    public bool IsPlaying { get; }
}

public static class UITween
{
    public static UITransition To(VisualElement element, Action<UIStyle> apply,
        float duration, Easing easing = Easing.EaseOut);
    public static UITransition Fade(VisualElement element, float from, float to,
        float duration, Easing easing = Easing.EaseOut);
}
```

### 19.11 使用示例

HUD 绑定：

```csharp
var hud = UIManager.LoadDocument("Assets/UI/HUD.ui");
hud.SetDataSource(new HudViewModel(player));

var hpLabel = hud.Query<Label>("#hpText");
var hpBar = hud.Query<ProgressBar>("#hpBar");
var pauseButton = hud.Query<Button>("#pauseButton");
pauseButton.OnClick += () => Game.TogglePause();

hud.Bindings.Bind(hpBar, nameof(ProgressBar.Value), player.Health);
hud.Bindings.BindCommand(pauseButton, "click", new RelayCommand(_ => Game.TogglePause()));
```

背包列表：

```csharp
var inventory = UIManager.LoadDocument("Assets/UI/Inventory.ui");
var list = inventory.Query<ListView<Item>>("#itemList");
list.ItemTemplate = item =>
{
    var row = inventory.Query<Panel>("#itemRowTemplate").Clone();
    row.Query<Label>(".name").Text = item.Name;
    row.Query<Image>(".icon").Texture = item.Icon;
    return row;
};
list.Items = player.Inventory.Items;
```

弹窗：

```csharp
var dialog = UIScreens.Modal("Assets/UI/Confirm.ui");
dialog.Query<Label>("#message").Text = "Delete this save?";
dialog.Query<Button>("#confirm").OnClick += () => { Save.Delete(); UIScreens.Pop(); };
dialog.Query<Button>("#cancel").OnClick += () => UIScreens.Pop();
```

自定义控件：

```csharp
public sealed class StatBar : VisualElement
{
    private readonly Label _value;
    private readonly ProgressBar _bar;

    public StatBar()
    {
        _bar = new ProgressBar();
        _value = new Label();
        Add(_bar);
        Add(_value);
    }

    public void SetValue(float current, float max)
    {
        _bar.Max = max;
        _bar.Value = current;
        _value.Text = $"{current:0}/{max:0}";
    }
}
```

### 19.12 原生互操作约定

- C# 元素对象持有原生句柄与文档代际，文档销毁后所有句柄失效。
- 查询返回托管包装，不复制原生树。
- 事件从原生泵入，托管侧只做分发。
- 列表虚拟化由原生布局驱动，托管只提供模板和数据。
- 销毁顺序：文档 -> 元素包装 -> 绑定上下文。

## 二十、关键决策与风险

1. Retained mode 为主，不做 immediate UI；ImGui 仅保留调试用途。
2. Flexbox 为主、锚点为辅，两者都支持。
3. 引入成熟第三方：Yoga、FreeType、HarfBuzz、msdfgen，避免自研布局与文本内核。
4. 样式与逻辑分离，ViewModel/Command 驱动 UI。
5. 输入必须由引擎统一泵入，且 UI 可消费以阻止穿透。
6. 编辑器与运行时共用 `.ui`/`.uis`，避免两套资产。
7. 保留现有 `UIManager` 门面与 JSON 解析作为过渡层，逐步迁移。

主要风险：

- 文本整形与字体回退复杂度高，需要单独里程碑。
- 世界空间 UI 的排序、遮挡与相机事件需要渲染侧配合。
- 列表虚拟化与绑定增量更新容易出错，需要测试覆盖。
- 编辑器设计器工作量大，应与运行时资产格式同步推进。
