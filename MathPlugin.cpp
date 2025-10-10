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
