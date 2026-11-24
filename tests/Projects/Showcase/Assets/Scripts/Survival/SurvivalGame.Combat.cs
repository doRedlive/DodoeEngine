namespace Showcase;

using GreenCake;
using System;
using System.Collections.Generic;

public partial class SurvivalGame
{
    private sealed class Enemy
    {
        public GameObject View;
        public float X, Y, Health, Speed, Radius, ContactDamage;
        public int Experience;
    }

    private sealed class Projectile
    {
        public GameObject View;
        public float X, Y, DX, DY, Damage, Life;
        public int HitsLeft;
        public readonly HashSet<Enemy> Hit = new();
    }

    private sealed class Pickup
    {
        public GameObject View;
        public float X, Y;
        public int Value;
        public bool Attracted;
    }

    private readonly List<Enemy> _enemies = new();
    private readonly List<Projectile> _projectiles = new();
    private readonly List<Pickup> _pickups = new();

    private void TickSpawning(float dt)
    {
        _spawnTimer -= dt;
        _eliteTimer -= dt;
        if (_eliteTimer <= 0f && _enemies.Count < maxEnemies)
        {
            SpawnEnemy(true);
            _eliteTimer = 30f;
        }
        if (_spawnTimer > 0f) return;
        _spawnTimer += Math.Max(0.18f, 1.05f - Elapsed * 0.002f);
        int batch = 1 + Math.Min(5, (int)(Elapsed / 60f));
        for (int i = 0; i < batch && _enemies.Count < maxEnemies; i++) SpawnEnemy(false);
    }

    private void SpawnEnemy(bool elite)
    {
        Vector3f pp = Player.Transform.Position;
        // Native orthographic rendering uses the window ratio, which has no public getter.
        // Configure this upper bound for the widest viewport used by the project.
        float aspect = spawnAspectRatio;
        float distance = 180f / cameraZoom * (float)Math.Sqrt(1f + aspect * aspect) + 8f;
        double angle = _random.NextDouble() * Math.PI * 2.0;
        float x = pp.x + (float)Math.Cos(angle) * distance;
        float y = pp.y + (float)Math.Sin(angle) * distance;
        int kind = elite ? 3 : _random.Next(Elapsed < 25f ? 1 : 3);
        float scale = 1f + Elapsed / 140f;
        float radius = kind == 3 ? 3f : kind == 2 ? 1.8f : kind == 1 ? 0.9f : 1.3f;
        float hp = kind == 3 ? 180f : kind == 2 ? 48f : kind == 1 ? 14f : 24f;
        float speed = kind == 3 ? 6f : kind == 2 ? 4.5f : kind == 1 ? 11f : 7f;
        Color tint = kind == 3 ? new Color(1f, 0.75f, 0.2f, 1f)
            : kind == 2 ? new Color(0.65f, 0.35f, 0.9f, 1f)
            : kind == 1 ? new Color(1f, 0.55f, 0.35f, 1f) : new Color(0.9f, 0.2f, 0.4f, 1f);
        _enemies.Add(new Enemy
        {
            View = CreateVisual(elite ? "Elite" : "Enemy", x, y, radius * 2f, tint),
            X = x, Y = y, Health = hp * scale, Radius = radius,
            Speed = speed * Math.Min(1.8f, 1f + Elapsed / 600f),
            ContactDamage = elite ? 22f : kind == 2 ? 16f : 10f,
            Experience = elite ? 18 : kind == 2 ? 4 : 2
        });
    }

    private void TickEnemies(float dt)
    {
        Vector3f pp = Player.Transform.Position;
        foreach (var e in _enemies)
        {
            float dx = pp.x - e.X, dy = pp.y - e.Y;
            float distance = (float)Math.Sqrt(dx * dx + dy * dy);
            float step = Math.Min(distance, e.Speed * dt);
            if (distance > 0.001f) { e.X += dx / distance * step; e.Y += dy / distance * step; }
            e.View.Transform.Position = new Vector3f(e.X, e.Y, 0f);
            float reach = e.Radius + Player.radius;
            if (DistanceSquared(pp.x, pp.y, e.X, e.Y) <= reach * reach)
                Player.TakeDamage(e.ContactDamage);
        }
    }

    private void TickWeapons(float dt)
    {
        Vector3f pp = Player.Transform.Position;
        _fireTimer -= dt;
        if (_fireTimer <= 0f)
        {
            Enemy target = null;
            float nearest = 85f * 85f;
            foreach (var e in _enemies)
            {
                float d = DistanceSquared(pp.x, pp.y, e.X, e.Y);
                if (d < nearest) { nearest = d; target = e; }
            }
            if (target != null)
            {
                _fireTimer = Player.FireInterval;
                double angle = Math.Atan2(target.Y - pp.y, target.X - pp.x);
                for (int n = 0; n < Player.ProjectileCount && _projectiles.Count < maxProjectiles; n++)
                {
                    double spread = angle + (n - (Player.ProjectileCount - 1) * 0.5) * 0.14;
                    _projectiles.Add(new Projectile
                    {
                        View = CreateVisual("Bolt", pp.x, pp.y, 0.8f, new Color(1f, 0.95f, 0.5f, 1f)),
                        X = pp.x, Y = pp.y, DX = (float)Math.Cos(spread), DY = (float)Math.Sin(spread),
                        Damage = Player.Damage, Life = 1.8f, HitsLeft = 1 + Player.Pierce
                    });
                }
            }
            else _fireTimer = 0f;
        }
        for (int i = _projectiles.Count - 1; i >= 0; i--)
        {
            Projectile b = _projectiles[i];
            float oldX = b.X, oldY = b.Y;
            b.X += b.DX * 65f * dt;
            b.Y += b.DY * 65f * dt;
            b.Life -= dt;
            // Find the first circle intersected by the swept segment, including initial overlap.
            // Repeat for piercing, retaining a per-projectile hit set across frames.
            while (b.HitsLeft > 0)
            {
                Enemy first = null;
                float firstTime = float.MaxValue;
                foreach (var e in _enemies)
                {
                    if (b.Hit.Contains(e)) continue;
                    float t = SegmentCircleTime(oldX, oldY, b.X, b.Y, e.X, e.Y, e.Radius + 0.4f);
                    if (t >= 0f && t < firstTime) { firstTime = t; first = e; }
                }
                if (first == null) break;
                b.Hit.Add(first);
                b.HitsLeft--;
                DamageEnemy(first, b.Damage);
            }
            if (b.Life <= 0f || b.HitsLeft == 0)
            {
                Recycle(b.View);
                _projectiles.RemoveAt(i);
            }
            else b.View.Transform.Position = new Vector3f(b.X, b.Y, 0f);
        }
        _auraTimer -= dt;
        if (Player.AuraLevel > 0 && _auraTimer <= 0f)
        {
            _auraTimer = 0.75f;
            float reach = 5f + Player.AuraLevel * 1.5f;
            for (int i = _enemies.Count - 1; i >= 0; i--)
            {
                Enemy e = _enemies[i];
                float r = reach + e.Radius;
                if (DistanceSquared(pp.x, pp.y, e.X, e.Y) <= r * r)
                    DamageEnemy(e, Player.Damage * (0.4f + 0.2f * Player.AuraLevel));
            }
        }
    }

    private void DamageEnemy(Enemy enemy, float damage)
    {
        enemy.Health -= damage;
        if (enemy.Health > 0f) return;
        _enemies.Remove(enemy);
        Recycle(enemy.View);
        Kills++;
        DropExperience(enemy.X, enemy.Y, enemy.Experience);
    }

    private void DropExperience(float x, float y, int value)
    {
        if (_pickups.Count >= maxPickups)
        {
            // Preserve XP at the cap by merging into the nearest existing gem.
            Pickup nearest = _pickups[0];
            float best = float.MaxValue;
            foreach (var p in _pickups)
            {
                float d = DistanceSquared(x, y, p.X, p.Y);
                if (d < best) { best = d; nearest = p; }
            }
            nearest.Value += value;
            return;
        }
        var view = CreateVisual("Experience", x, y, 0.9f, new Color(0.25f, 1f, 0.55f, 1f));
        view.Transform.Rotation = new Vector3f(0f, 0f, 45f);
        _pickups.Add(new Pickup { View = view, X = x, Y = y, Value = value });
    }

    private void TickPickups(float dt)
    {
        Vector3f pp = Player.Transform.Position;
        for (int i = _pickups.Count - 1; i >= 0; i--)
        {
            Pickup p = _pickups[i];
            float dx = pp.x - p.X, dy = pp.y - p.Y;
            float distance = (float)Math.Sqrt(dx * dx + dy * dy);
            if (distance <= Player.PickupRadius) p.Attracted = true;
            float step = p.Attracted ? (Player.moveSpeed + 20f) * dt : 0f;
            if (distance <= Player.radius + 0.5f || (p.Attracted && distance <= step))
            {
                Experience += p.Value;
                Recycle(p.View);
                _pickups.RemoveAt(i);
            }
            else if (p.Attracted && distance > 0.001f)
            {
                p.X += dx / distance * step;
                p.Y += dy / distance * step;
                p.View.Transform.Position = new Vector3f(p.X, p.Y, 0f);
            }
        }
    }

    private static float DistanceSquared(float ax, float ay, float bx, float by)
    {
        float dx = ax - bx, dy = ay - by;
        return dx * dx + dy * dy;
    }

    private static float SegmentCircleTime(float ax, float ay, float bx, float by, float cx, float cy, float radius)
    {
        float dx = bx - ax, dy = by - ay, ox = ax - cx, oy = ay - cy;
        float c = ox * ox + oy * oy - radius * radius;
        if (c <= 0f) return 0f;
        float a = dx * dx + dy * dy;
        if (a < 0.000001f) return -1f;
        float b = ox * dx + oy * dy;
        float discriminant = b * b - a * c;
        if (discriminant < 0f) return -1f;
        float t = (-b - (float)Math.Sqrt(discriminant)) / a;
        return t >= 0f && t <= 1f ? t : -1f;
    }
}
