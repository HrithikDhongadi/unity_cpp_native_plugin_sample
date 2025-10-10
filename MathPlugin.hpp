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
