namespace Showcase;

using System;
using System.Collections.Generic;

public partial class SurvivalGame
{
    private enum Upgrade { Power, Haste, Multishot, Pierce, Speed, Magnet, Vitality, Aura, Heal }
    private readonly Upgrade[] _choices = new Upgrade[3];

    private void TryLevelUp()
    {
        if (Experience < NextLevelExperience) return;
        Experience -= NextLevelExperience;
        Level++;
        var pool = new List<Upgrade> { Upgrade.Power, Upgrade.Vitality, Upgrade.Heal };
        if (Player.FireInterval > 0.12f) pool.Add(Upgrade.Haste);
        if (Player.ProjectileCount < 5) pool.Add(Upgrade.Multishot);
        if (Player.Pierce < 4) pool.Add(Upgrade.Pierce);
        if (Player.moveSpeed < 32f) pool.Add(Upgrade.Speed);
        if (Player.PickupRadius < 28f) pool.Add(Upgrade.Magnet);
        if (Player.AuraLevel < 5) pool.Add(Upgrade.Aura);
        for (int i = 0; i < _choices.Length; i++)
        {
            int index = _random.Next(pool.Count);
            _choices[i] = pool[index];
            pool.RemoveAt(index);
        }
        State = SurvivalState.ChoosingUpgrade;
    }

    public string GetUpgradeText(int index)
    {
        if (index < 0 || index >= _choices.Length) return "";
        return _choices[index] switch
        {
            Upgrade.Power => "Power: damage +25%",
            Upgrade.Haste => "Haste: attack interval -15%",
            Upgrade.Multishot => "Multishot: +1 projectile",
            Upgrade.Pierce => "Pierce: hit +1 enemy per bolt",
            Upgrade.Speed => "Speed: movement +12%",
            Upgrade.Magnet => "Magnet: pickup range +35%",
            Upgrade.Vitality => "Vitality: max HP +25, heal 25",
            Upgrade.Aura => "Aura: unlock / strengthen nearby damage",
            _ => "Recover: restore 40% max HP"
        };
    }

    public void SelectUpgrade(int index)
    {
        if (State != SurvivalState.ChoosingUpgrade || index < 0 || index >= _choices.Length) return;
        switch (_choices[index])
        {
            case Upgrade.Power: Player.Damage *= 1.25f; break;
            case Upgrade.Haste: Player.FireInterval = Math.Max(0.12f, Player.FireInterval * 0.85f); break;
            case Upgrade.Multishot: Player.ProjectileCount++; break;
            case Upgrade.Pierce: Player.Pierce++; break;
            case Upgrade.Speed: Player.moveSpeed = Math.Min(32f, Player.moveSpeed * 1.12f); break;
            case Upgrade.Magnet: Player.PickupRadius = Math.Min(28f, Player.PickupRadius * 1.35f); break;
            case Upgrade.Vitality: Player.maxHealth += 25f; Player.Heal(25f); break;
            case Upgrade.Aura: Player.AuraLevel++; break;
            case Upgrade.Heal: Player.Heal(Player.maxHealth * 0.4f); break;
        }
        State = SurvivalState.Playing;
        TryLevelUp(); // Banked XP survives the menu and can earn several consecutive choices.
    }
}
