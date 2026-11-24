using GreenCake;
using System;

public class GameController : CakeBehaviour
{
    public int testIntValue = 100;
    public float testFloatValue = 10.0f;
    public bool testBoolValue = false;
    public int testIntValue2 = 10;
    public int testIntValue3 = 1;
    public string testStringValue = "Test";

    private bool _firstUpdate = false;

    public override void Start()
    {
        Debug.Log("GameController.Start");
        Debug.Log($"Int: {testIntValue}, Float: {testFloatValue}");
    }

    public override void Update()
    {
        if (!_firstUpdate)
        {
            Debug.Log("GameController.Update");
            _firstUpdate = true;
        }
    }
}
