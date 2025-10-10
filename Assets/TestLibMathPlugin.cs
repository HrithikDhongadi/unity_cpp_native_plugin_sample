using System;
using System.Runtime.InteropServices;
using UnityEngine;

public class TestLibMathPlugin : MonoBehaviour
{
    #if UNITY_STANDALONE_WIN
            const string DLL_NAME = "MathPlugin";
    #elif UNITY_ANDROID
            const string DLL_NAME = "MathPlugin";
    #elif UNITY_STANDALONE_LINUX
    const string DLL_NAME = "libMathPlugin.so";
    #elif UNITY_STANDALONE_OSX
        const string DLL_NAME = "libMathPlugin.dylib";
    #endif

    [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
    private static extern void InitPlugin();
    [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
    private static extern int AddNumbers(int a, int b);
    [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
    private static extern int MultiplyNumbers(int a, int b);
    [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
    private static extern IntPtr GetPluginInfo();
    [DllImport(DLL_NAME)]
    private static extern int PrintMsg(int dummy); // Android requires at least one argument
    [DllImport(DLL_NAME, CallingConvention = CallingConvention.Cdecl)]
    private static extern void ShutdownPlugin();

    void Start()
    {
        InitPlugin();

        int sum = AddNumbers(7, 5);
        int product = MultiplyNumbers(7, 5);
        string info = Marshal.PtrToStringAnsi(GetPluginInfo());

        Debug.Log($"Sum: {sum}, Product: {product}");
        Debug.Log("Plugin Info: " + info);

        PrintMsg(0);

        ShutdownPlugin();
    }

    // Update is called once per frame
    void Update()
    {
        
    }
}
