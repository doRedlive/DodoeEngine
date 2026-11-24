namespace Showcase;

using GreenCake;
using System;

public class PlayerController : CakeBehaviour
{
    public float moveSpeed = 18f;
    public float maxHealth = 100f;
    public float radius = 1.2f;

    public float Health { get; private set; }
    public float Damage { get; internal set; }
    public float FireInterval { get; internal set; }
    public float PickupRadius { get; internal set; }
    public int ProjectileCount { get; internal set; }
    public int Pierce { get; internal set; }
    public int AuraLevel { get; internal set; }
    public bool Dead => Health <= 0f;

    private float _invulnerability;
    private SpriteRendererComponent _body;

    // Explicit initialization keeps runtime AddComponent/Awake ordering irrelevant.
    internal void ResetRun()
    {
        moveSpeed = Math.Max(1f, moveSpeed);
        maxHealth = Math.Max(1f, maxHealth);
        radius = Math.Max(0.2f, radius);
        Health = maxHealth;
        Damage = 12f;
        FireInterval = 0.55f;
        PickupRadius = 7f;
        ProjectileCount = 1;
        Pierce = 0;
        AuraLevel = 0;
        _invulnerability = 0f;
        _body = GetOrAddComponent<SpriteRendererComponent>();
        Transform.Scale = new Vector3f(radius * 2f, radius * 2f, 1f);
        Transform.Position = new Vector3f(0f, 0f, 0f);
        _body.Color = new Color(0.3f, 0.95f, 1f, 1f);
    }

    internal void Tick(float dt, float arenaRadius)
    {
        _invulnerability = Math.Max(0f, _invulnerability - dt);
        Vector2f move = Input.GetActionVector2(SurvivalGame.InputMap + "/Move");
        float length = (float)Math.Sqrt(move.x * move.x + move.y * move.y);
        if (length > 1f) { move.x /= length; move.y /= length; }
        Vector3f p = Transform.Position;
        p.x = Math.Clamp(p.x + move.x * moveSpeed * dt, -arenaRadius, arenaRadius);
        p.y = Math.Clamp(p.y + move.y * moveSpeed * dt, -arenaRadius, arenaRadius);
        Transform.Position = p;
        bool flash = _invulnerability > 0f && (int)(_invulnerability * 18f) % 2 == 0;
        _body.Color = flash ? Color.White : new Color(0.3f, 0.95f, 1f, 1f);
    }

    internal void TakeDamage(float amount)
    {
        if (Dead || _invulnerability > 0f) return;
        Health = Math.Max(0f, Health - Math.Max(0f, amount));
        _invulnerability = 0.65f;
    }

    internal void Heal(float amount) => Health = Math.Min(maxHealth, Health + Math.Max(0f, amount));
}
