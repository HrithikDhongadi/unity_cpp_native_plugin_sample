# 🧩 Unity C++ Native Plugin Example

This project demonstrates how to **integrate native C++ code into Unity** using a shared library (`.so` on Linux / `.dll` on Windows / `.dylib` on macOS).
It covers:

* A **C++ class-based plugin** (`MathPlugin`)
* **Cross-platform export handling**
* **Unity C# interop via DllImport**
* A minimal working example for Linux and Unity

---

## 📁 Project Structure

```
unity_cpp_native_plugin/
├── MathPlugin.hpp
├── MathPlugin.cpp
├── libMathPlugin.so        # (built output for Linux)
└── Assets/
    ├── Plugins/
    │   └── x86_64/
    │       └── libMathPlugin.so
    └── TestLibMathPlugin.cs
```

---

## ⚙️ C++ Code Overview

### `MathPlugin.hpp`

```cpp
#pragma once
#include <string>

#if defined(_WIN32) || defined(_WIN64)
    #define EXPORT_API __declspec(dllexport)
#else
    #define EXPORT_API __attribute__((visibility("default")))
#endif

class MathPlugin
{
public:
    MathPlugin();
    ~MathPlugin();

    /// @brief Adds two integers.
    /// @param a The first number.
    /// @param b The second number.
    /// @return The sum of a and b.
    int Add(int a, int b);

    /// @brief Multiplies two integers.
    /// @param a The first number.
    /// @param b The second number.
    /// @return The product of a and b.
    int Multiply(int a, int b);

    /// @brief Gets the version of the plugin.
    /// @return A string containing the version information.
    std::string GetVersion();

    /// @brief Prints a message to the cpp debug.
    /// @return None
    void PrintMessage();
};

// C-style exported functions for Unity
extern "C"
{
    /// @brief  Initializes the MathPlugin instance in C# script. Must be called before any other function.
    /// @return None
    EXPORT_API void InitPlugin();

    /// @brief Extern version of Add.
    /// @param a The first number.
    /// @param b The second number.
    /// @return The sum of a and b.
    EXPORT_API int AddNumbers(int a, int b);

    /// @brief Extern version of Multiply.
    /// @param a The first number.
    /// @param b The second number.
    /// @return The product of a and b.
    EXPORT_API int MultiplyNumbers(int a, int b);

    /// @brief Gets plugin information.
    /// @return A string containing plugin version information.
    EXPORT_API const char* GetPluginInfo();

    /// @brief Extern version of PrintMessage.
    /// @param dummy An integer parameter to avoid signature conflict.
    /// @return 1 if the message was printed successfully, 0 otherwise.
    EXPORT_API int PrintMsg(int dummy); // Added dummy parameter to avoid signature conflict
    
    /// @brief Shuts down the MathPlugin instance. Should be called when the plugin is no longer needed.
    /// @return None
    EXPORT_API void ShutdownPlugin();
}
```

### `MathPlugin.cpp`

```cpp
#include "MathPlugin.hpp"
#include <string>
#include <iostream>

static MathPlugin *g_pluginInstance = nullptr;

extern "C"
{
    EXPORT_API void InitPlugin()
    {
        if (!g_pluginInstance)
        {
            g_pluginInstance = new MathPlugin();
            std::cout << "MathPlugin initialized." << std::endl;
        }
    }

    EXPORT_API int AddNumbers(int a, int b)
    {
        if (!g_pluginInstance)
            return 0;
        return g_pluginInstance->Add(a, b);
    }

    EXPORT_API int MultiplyNumbers(int a, int b)
    {
        if (!g_pluginInstance)
            return 0;
        return g_pluginInstance->Multiply(a, b);
    }

    EXPORT_API int PrintMsg(int dummy) // Added dummy parameter to avoid signature conflict
    {
        if (!g_pluginInstance)
            return 0;
        g_pluginInstance->PrintMessage();
        return 1;
    }

    EXPORT_API const char *GetPluginInfo()
    {
        static std::string info;
        if (!g_pluginInstance)
            info = "Plugin not initialized!";
        else
            info = g_pluginInstance->GetVersion();
        return info.c_str();
    }    

    EXPORT_API void ShutdownPlugin()
    {
        delete g_pluginInstance;
        g_pluginInstance = nullptr;
    }
}

// -------- MathPlugin class implementation --------
MathPlugin::MathPlugin() {}

MathPlugin::~MathPlugin() {}

int MathPlugin::Add(int a, int b) 
{ 
    return a + b; 
}

int MathPlugin::Multiply(int a, int b)
{
    return a * b;
}

std::string MathPlugin::GetVersion() 
{ 
    return "MathPlugin v1.0"; 
}

void MathPlugin::PrintMessage()
{
    std::printf("Hello from MathPlugin!\n");
    return;
}
```

---

## 🧠 How It Works

1. The plugin defines a global `MathPlugin` instance (`g_pluginInstance`).
2. Unity calls `InitPlugin()` once at startup to initialize it.
3. Functions like `AddNumbers()` and `MultiplyNumbers()` call into that class.
4. `if (!g_pluginInstance)` prevents null pointer crashes if the plugin isn’t initialized yet.
5. Unity accesses these native methods using `DllImport`.

---

## 🧰 Build Instructions

### 🔹 Linux / macOS

```bash
g++ -shared -fPIC MathPlugin.cpp -o libMathPlugin.so
```

### 🔹 Windows (Visual Studio)

* Create a **Dynamic-Link Library (DLL)** project.
* Add both `.hpp` and `.cpp` files.
* Build → output: `MathPlugin.dll`.

---

## 🧩 Unity Integration

### `Assets/TestLibMathPlugin.cs`

```csharp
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
```

---

## 📂 Unity Setup

1. Copy your built plugin (`libMathPlugin.so` / `MathPlugin.dll`) to:

   ```
   Assets/Plugins/x86_64/
   ```
2. Attach the `TestLibMathPlugin` script to any GameObject in a new scene.
3. Run the scene.

---

## ✅ Expected Output (Unity Console)

```
Sum: 12, Product: 35
Plugin Info: MathPlugin v1.0
```

---

## 🧩 Optional: Verify Exported Symbols (Linux)

```bash
nm -D libMathPlugin.so | grep PrintMessage
```

You should see:

```
0000000000001230 T PrintMessage
```

---

## 🧠 Summary

| Platform | Output File         | Unity Path               |
| -------- | ------------------- | ------------------------ |
| Windows  | MathPlugin.dll      | `Assets/Plugins/x86_64/` |
| Linux    | libMathPlugin.so    | `Assets/Plugins/x86_64/` |
| macOS    | libMathPlugin.dylib | `Assets/Plugins/`        |

---

## 🧱 Future Improvements

* Pass arrays, structs, or Vector3 between Unity and C++
* Call back from C++ to C# (for logging or progress updates)
* Cross-compile using **CMake**

---
