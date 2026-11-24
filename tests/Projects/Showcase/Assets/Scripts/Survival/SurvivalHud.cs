namespace Showcase;

using GreenCake;
using System;

// Plain C# presenter; it has no independent Update and owns only its prefixed UI subtree.
internal sealed class SurvivalHud
{
    private string _lastMessage;
    private int _lastSecond = -1;
    private int _lastLevel = -1;
    private int _lastKills = -1;

    public SurvivalHud(string id)
    {
        _ = id;
    }

    public void Refresh(SurvivalGame game, bool force)
    {
        int second = (int)game.Elapsed;
        if (force || second != _lastSecond || game.Level != _lastLevel || game.Kills != _lastKills)
        {
            Debug.Log($"[Survival] {second / 60:00}:{second % 60:00}  LV {game.Level}  KILLS {game.Kills}  HP {Math.Ceiling(game.Player.Health)}/{game.Player.maxHealth:0}");
            _lastSecond = second;
            _lastLevel = game.Level;
            _lastKills = game.Kills;
        }
        string message = game.State switch
        {
            SurvivalState.ChoosingUpgrade => "[Survival] LEVEL UP: 1) " + game.GetUpgradeText(0) + "  2) " + game.GetUpgradeText(1) + "  3) " + game.GetUpgradeText(2),
            SurvivalState.Paused => "[Survival] PAUSED - Esc to resume, R to restart",
            SurvivalState.Defeat => "[Survival] DEFEAT - press R to restart",
            SurvivalState.Victory => "[Survival] VICTORY - press R to restart",
            _ => null
        };
        if (message != null && (force || message != _lastMessage))
        {
            Debug.Log(message);
            _lastMessage = message;
        }
    }

    public void Hide()
    {
    }
}
