namespace GreenCake;

public class Debug
{
    public static void Log(string message)
    {
        NativeCalls.Native_Log(message, 0);
    }

    public static void LogError(string message)
    {
        NativeCalls.Native_Log(message, 2);
    }

    public static void LogWarning(string message)
    {
        NativeCalls.Native_Log(message, 1);
    }
}
