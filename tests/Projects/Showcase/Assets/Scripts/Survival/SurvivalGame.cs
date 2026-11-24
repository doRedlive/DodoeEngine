namespace Showcase;

using GreenCake;
using System;
using System.Collections.Generic;

public enum SurvivalState { Playing, Paused, ChoosingUpgrade, Defeat, Victory }

public partial class SurvivalGame : CakeBehaviour
{
    public float runDuration = 600f;
    public float arenaRadius = 160f;
    public float cameraZoom = 4.5f;
    public float spawnAspectRatio = 2.4f;
    public int maxEnemies = 180;
    public int maxProjectiles = 160;
    public int maxPickups = 250;
    public int randomSeed = 0;

    public SurvivalState State { get; private set; }
    public float Elapsed { get; private set; }
    public int Kills { get; private set; }
    public int Level { get; private set; }
    public int Experience { get; private set; }
    public int NextLevelExperience => 8 + (Level - 1) * 5;
    public PlayerController Player { get; private set; }
    internal const string InputMap = "ShowcaseSurvival";

    private static SurvivalGame _active;
    private bool _initialized;
    private Random _random;
    private GameObject _camera;
    private bool _ownsCamera;
    private Vector3f _originalCameraPosition;
    private float _originalCameraZoom;
    private Color _originalBackground;
    private SurvivalHud _hud;
    private float _spawnTimer, _fireTimer, _auraTimer, _eliteTimer;
    private readonly List<GameObject> _owned = new();
    private readonly Stack<GameObject> _freeVisuals = new();

    public override void Start()
    {
        if (_active != null && _active != this)
        {
            Debug.LogWarning("Only one Showcase.SurvivalGame may be active per scene.");
            Enabled = false;
            return;
        }
        _active = this;
        runDuration = Math.Clamp(runDuration, 30f, 3600f);
        arenaRadius = Math.Clamp(arenaRadius, 80f, 1000f);
        cameraZoom = Math.Clamp(cameraZoom, 2f, 12f);
        spawnAspectRatio = Math.Clamp(spawnAspectRatio, 1f, 6f);
        maxEnemies = Math.Clamp(maxEnemies, 10, 500);
        maxProjectiles = Math.Clamp(maxProjectiles, 8, 400);
        maxPickups = Math.Clamp(maxPickups, 10, 500);
        RegisterInput();
        foreach (var go in SceneManager.ActiveScene.GetAllGameObjects())
        {
            if (go.GetComponent<CameraComponent>() != null) { _camera = go; break; }
        }
        if (_camera == null)
        {
            _camera = GameObject.Create("Survival Camera");
            _camera.AddComponent<CameraComponent>(); // Native default is orthographic.
            _ownsCamera = true;
        }
        _originalCameraPosition = _camera.Transform.Position;
        _originalCameraZoom = _camera.GetComponent<CameraComponent>().Zoom;
        _originalBackground = _camera.GetComponent<CameraComponent>().Background;
        _camera.GetComponent<CameraComponent>().Zoom = cameraZoom;
        _camera.GetComponent<CameraComponent>().Background = new Color(0.035f, 0.045f, 0.075f, 1f);
        _hud = new SurvivalHud("survival_" + GameObject.ID);
        _initialized = true;
        Restart();
    }

    public void Restart()
    {
        if (!_initialized) return;
        ClearRun();
        _random = randomSeed == 0 ? new Random() : new Random(randomSeed);
        Player = CreateVisual("Survivor", 0f, 0f, 2.4f, Color.White).AddComponent<PlayerController>();
        Player.ResetRun();
        CreateBoundary();
        Elapsed = 0f;
        Kills = 0;
        Level = 1;
        Experience = 0;
        _spawnTimer = 0.5f;
        _fireTimer = _auraTimer = 0f;
        _eliteTimer = 30f;
        State = SurvivalState.Playing;
        FollowCamera();
        _hud.Refresh(this, true);
    }

    public override void Update()
    {
        if (!_initialized) return;
        if ((State == SurvivalState.Defeat || State == SurvivalState.Victory || State == SurvivalState.Paused)
            && Pressed("Restart")) { Restart(); return; }
        if (Pressed("Pause"))
        {
            if (State == SurvivalState.Playing) State = SurvivalState.Paused;
            else if (State == SurvivalState.Paused) State = SurvivalState.Playing;
        }
        // Consume only one choice per frame; another earned level gets its own choice screen.
        if (State == SurvivalState.ChoosingUpgrade)
        {
            for (int i = 0; i < 3; i++)
                if (Pressed("Choice" + (i + 1))) { SelectUpgrade(i); break; }
            _hud.Refresh(this, false);
            return;
        }
        if (State == SurvivalState.Playing)
        {
            // Bound a stalled frame; all simulation clocks share this same delta.
            float dt = Math.Clamp(Time.DeltaTime, 0f, 0.05f);
            if (dt > 0f)
            {
                Elapsed = Math.Min(runDuration, Elapsed + dt);
                Player.Tick(dt, arenaRadius);
                TickSpawning(dt);
                TickWeapons(dt);
                TickEnemies(dt);
                if (Player.Dead) State = SurvivalState.Defeat;
                else
                {
                    TickPickups(dt);
                    if (Elapsed >= runDuration) State = SurvivalState.Victory;
                    else TryLevelUp();
                }
                FollowCamera();
            }
        }
        _hud.Refresh(this, false);
    }

    private void FollowCamera()
    {
        Vector3f p = Player.Transform.Position;
        // Camera looks down -Z in the default 2D configuration.
        _camera.Transform.Position = new Vector3f(p.x, p.y, _ownsCamera ? 10f : _originalCameraPosition.z);
    }

    private static bool Pressed(string action) => Input.WasActionPressed(InputMap + "/" + action);

    private static void RegisterInput()
    {
        Input.RegisterActionMap(InputMap, 50);
        Input.RegisterAction(InputMap, "Move", InputActionValueType.Axis2D);
        Input.BindKey2D(InputMap, "Move", KeyCode.W, 0f, 1f);
        Input.BindKey2D(InputMap, "Move", KeyCode.S, 0f, -1f);
        Input.BindKey2D(InputMap, "Move", KeyCode.A, -1f, 0f);
        Input.BindKey2D(InputMap, "Move", KeyCode.D, 1f, 0f);
        Input.BindKey2D(InputMap, "Move", KeyCode.UpArrow, 0f, 1f);
        Input.BindKey2D(InputMap, "Move", KeyCode.DownArrow, 0f, -1f);
        Input.BindKey2D(InputMap, "Move", KeyCode.LeftArrow, -1f, 0f);
        Input.BindKey2D(InputMap, "Move", KeyCode.RightArrow, 1f, 0f);
        BindButton("Pause", KeyCode.Escape);
        BindButton("Restart", KeyCode.R);
        BindButton("Choice1", KeyCode.Alpha1);
        BindButton("Choice2", KeyCode.Alpha2);
        BindButton("Choice3", KeyCode.Alpha3);
        Input.SetActionMapEnabled(InputMap, true);
    }

    private static void BindButton(string name, KeyCode key)
    {
        Input.RegisterAction(InputMap, name, InputActionValueType.Button);
        Input.BindKey(InputMap, name, key);
    }

    private GameObject CreateVisual(string name, float x, float y, float size, Color color)
    {
        GameObject go = null;
        while (_freeVisuals.Count > 0 && go == null)
        {
            var candidate = _freeVisuals.Pop();
            if (IsLiveVisual(candidate) && candidate.HasComponent<SpriteRendererComponent>())
                go = candidate;
            else
            {
                _owned.Remove(candidate);
                if (IsLiveVisual(candidate)) GameObject.Destroy(candidate);
            }
        }
        if (go == null)
        {
            go = GameObject.Create(name);
            _owned.Add(go);
        }
        go.Name = name;
        go.ActiveSelf = true;
        go.Transform.Position = new Vector3f(x, y, 0f);
        go.Transform.Rotation = new Vector3f(0f, 0f, 0f);
        var sprite = go.GetComponent<SpriteRendererComponent>() ?? go.AddComponent<SpriteRendererComponent>();
        // Unlike RectRendererComponent, this type is registered for dynamic addition.
        if (!go.HasComponent<SpriteRendererComponent>())
        {
            GameObject.Destroy(go);
            _owned.Remove(go);
            throw new InvalidOperationException("Survival visual creation failed: SpriteRendererComponent was not added.");
        }
        sprite.Pivot = new Vector2f(0.5f, 0.5f);
        sprite.Color = color;
        go.Transform.Scale = new Vector3f(size, size, 1f);
        return go;
    }

    private void Recycle(GameObject go)
    {
        if (!IsLiveVisual(go)) { _owned.Remove(go); return; }
        if (!go.ActiveSelf) return;
        HideVisual(go);
        _freeVisuals.Push(go);
    }

    private static void HideVisual(GameObject go)
    {
        if (!IsLiveVisual(go)) return;
        // ActiveSelf only gates managed behaviours in this engine version.
        // A zero scale also hides the native sprite without touching its renderer.
        go.Transform.Scale = new Vector3f(0f, 0f, 1f);
        go.ActiveSelf = false;
    }

    private static bool IsLiveVisual(GameObject go) => go != null && go.Scene != null
        && go.Scene.IsLoaded && go.Scene.FindByID(go.ID) == go
        && go.HasComponent<TransformComponent>();

    private void CreateBoundary()
    {
        Color tint = new Color(0.18f, 0.3f, 0.4f, 1f);
        for (int side = -1; side <= 1; side += 2)
        {
            float edge = side * (arenaRadius + 2f);
            CreateVisual("Arena edge", edge, 0f, 1f, tint).Transform.Scale = new Vector3f(0.5f, arenaRadius * 2f + 4f, 1f);
            CreateVisual("Arena edge", 0f, edge, 1f, tint).Transform.Scale = new Vector3f(arenaRadius * 2f + 4f, 0.5f, 1f);
        }
    }

    private void ClearRun()
    {
        foreach (var go in _owned)
        {
            if (!go.Scene.IsLoaded) continue; // Scene unload may already have removed native entities.
            HideVisual(go); // Native destruction is deferred; hide immediately.
            GameObject.Destroy(go);
        }
        _owned.Clear();
        _freeVisuals.Clear();
        _enemies.Clear();
        _projectiles.Clear();
        _pickups.Clear();
        Player = null;
    }

    public override void OnDestroy()
    {
        if (_active != this) return;
        _initialized = false;
        ClearRun();
        _hud?.Hide();
        Input.UnregisterActionMap(InputMap);
        if (_ownsCamera && _camera != null && _camera.Scene.IsLoaded) GameObject.Destroy(_camera);
        else if (!_ownsCamera && _camera != null && _camera.Scene.IsLoaded)
        {
            _camera.Transform.Position = _originalCameraPosition;
            _camera.GetComponent<CameraComponent>().Zoom = _originalCameraZoom;
            _camera.GetComponent<CameraComponent>().Background = _originalBackground;
        }
        _active = null;
    }
}
