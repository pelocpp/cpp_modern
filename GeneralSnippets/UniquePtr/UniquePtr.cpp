// ===============================================================================
// UniquePtr.cpp // std::unique_ptr
// ===============================================================================

module;

#include <stdio.h>
#include <windows.h>

#include <memory>     // module implementation too unstable
#include <print>      // module implementation too unstable

module modern_cpp:unique_ptr;

import std;

namespace {

    void unique_pointer_01()
    {
        // create a unique_ptr to an int with value 123
        std::unique_ptr<int> ptr1{ new int{ 123 } };
        // or
        // std::unique_ptr<int> ptr1{ std::make_unique<int>(123) };
        // or
        // auto ptr1{ std::make_unique<int>(123) };

        // access value behind smart pointer
        int n = *ptr1;
        std::println("*ptr1:   {}", n);

        // access value using reference
        int& ri = *ptr1;
        // int& ri = *ptr1.get();  // works too
        ri++;
        std::println("ri:      {}", ri);

        // access value using raw pointer
        int* ip = ptr1.get();
        (*ip)++;
        int m = *ip;
        std::println("*ip:     {}", m);

        /* move construction: another std::unique_ptr by moving 'ptr1' to 'ptr2',
         *'ptr1' doesn't own the object anymore
         */

        std::unique_ptr<int> ptr2 = std::move(ptr1);
        // std::println("*ptr1:   {}", *ptr1);    // crashes 
        m = *ptr2;
        std::println("*ptr2:   {}", m);

        {
            // move assignment
            std::unique_ptr<int> ptr3;
            ptr3 = std::move(ptr2);
            m = *ptr3;
            std::println("*ptr3:   {}", m);
        }

        // Note: pointer behind std::unique_ptr's has been released
    }

    // ===========================================================================

    std::unique_ptr<int> loadUniquePointer()
    {
        std::unique_ptr<int> ptr{ std::make_unique<int>(123) };
        return ptr;
    }

    void storeUniquePointer(std::unique_ptr<int>& ptr)
    {
        std::println("*ptr:    {}", *ptr);
        (*ptr)++;
        std::println("*ptr:    {}", *ptr);

        // take ownership right now:
        // std::unique_ptr<int> ptr2{ std::move(ptr) };
    }

    void storeUniquePointerSafe(const std::unique_ptr<int>& ptr)
    {
        std::println("*ptr:    {}", *ptr);
        (*ptr)++;
        std::println("*ptr:    {}", *ptr);

        // ownership CANNOT be taken right now - ptr is const:
        // std::unique_ptr<int> ptr2{ std::move(ptr) };
    }

    void storeUniquePointerAsSink(std::unique_ptr<int> ptr)
    {
        std::println("*ptr:    {}", *ptr);
        (*ptr)++;
        std::println("*ptr:    {}", *ptr);

        // ptr is destroyed at the end of the function!
    }

    void storeUniquePointerAlternate(int* ptr)
    {
        std::println("*ptr:    {}", *ptr);
        (*ptr)++;
        std::println("*ptr:    {}", *ptr);

        // A) taking ownership right now: MAKES NO SENSE
        // B) delete: Under no circumstances: 
        //    pointer is owned by accompanied Unique Ptr
    }

    void unique_pointer_02()
    {
        // retrieving a unique pointer from a function
        std::unique_ptr<int> ptr{ loadUniquePointer() };
        std::println("*ptr:    {}", *ptr);

        // provide a function with a unique pointer: who owns the pointer now?
        storeUniquePointer(ptr);

        // C++ Core Guidelines
        // provide a function with a unique pointer: Call-by-Value / Sink-Pattern
        // Owner-Ship is taken / unique pointer is passed by value / std::move is needed
        storeUniquePointerAsSink(std::move(ptr));

        // or
        // C++ Core Guidelines
        // storeUniquePointerAlternate(ptr.get());

        // does this work?
        // std::println("*ptr:    {}", *ptr);
    }

    // ===========================================================================
    // accessing the allocated memory does not necessarily require the smart pointer
    // C++ Core Guidelines: For general use, take T* or T& arguments rather than smart pointers
    // https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#rf-smart

    void processDataCLike(const std::string* data)
    {
        if (data != nullptr) {
            std::println("Data: {}", *data);
        }
    }

    void processDataCppLike(const std::string& data)
    {
        std::println("Data: {}", data);
    }

    void unique_pointer_03()
    {
        auto ptr1 = std::make_unique<std::string>("123");
        auto ptr2 = std::make_unique<std::string>("456");

        std::vector<std::unique_ptr<std::string>> vec;

        vec.push_back(std::move(ptr1));
        vec.push_back(std::move(ptr2));

        // ===================================

        auto ptr = std::move(vec[0]);

        processDataCLike(ptr.get());    // C-Stylistics, using native address 

        processDataCppLike(*ptr.get()); // C++-Stylistics, using reference syntax
        // or
        processDataCppLike(*ptr);       // C++-Stylistics, using reference syntax

        // ===================================

        auto& sp = *vec[1];

        processDataCLike(&sp);         // C-Stylistics, using native address 

        processDataCppLike(sp);        // C++-Stylistics, using reference syntax
    }

    // ===========================================================================
    // std::unique_ptr with arrays

    class A {
    public:
        A() {
            std::println("Constructor A called");
        }

        ~A() {
            std::println("Destructor A called");
        }
    };

    void unique_pointer_04()
    {
        // creates a unique_ptr to an array of 5 A objects
        std::unique_ptr<A[]> ptr{ std::make_unique<A[]>(5) };
        ptr.reset();
    }

    // ===========================================================================
    // Source Sink Pattern

    std::unique_ptr<int> createResource(int value)
    {
        std::unique_ptr<int> ptr{ std::make_unique<int>(value) };
        return ptr;
    }

    void consumeResource(std::unique_ptr<int> ptr)  // call by-value (!)
    {
        std::println("*ptr:    {}", *ptr);
        // now *ptr is deleted 
    }

    void unique_pointer_05()
    {
        // creating a unique pointer with the help of a creator function
        std::unique_ptr<int> ptr{ createResource(123) };
        std::println("*ptr:    {}", *ptr);

        // Pass unique pointer to another function:
        // No need for explicit std::move, temporary is captured as RValue reference
        // so the std::unique_ptr's move constructor is automatically invoked
        consumeResource(createResource(456));
    }

    // ===========================================================================
    // Wrapping Resource Handles

    // stateless callable object to close FILE files
    struct FILE_Deleter
    {
        void operator() (FILE* pFile) const
        {
            if (pFile != (FILE*)0) {
                fclose(pFile);
            }
        }
    };

    using FILE_UniquePtr = std::unique_ptr<FILE, FILE_Deleter>;

    FILE_UniquePtr make_fopen(const char* fileName, const char* mode)
    {
        FILE* file{ nullptr };
        auto err{ fopen_s(&file, fileName, mode) };
        if (err != 0)
        {
            // print error info
            std::println("Cannot open file {}!", fileName);
            return nullptr;
        }

        return FILE_UniquePtr{ file };
    }

    void unique_pointer_06()
    {
        const char* fileName{ "..\\GeneralSnippets\\UniquePtr\\UniquePtr.cpp" };

        FILE_UniquePtr pInputFilePtr{ make_fopen(fileName, "r") };

        if (!pInputFilePtr) {
            std::println("Done.");
            return;
        }
        else {
            FILE* fp{ pInputFilePtr.get() };
            char buf[512];
            fgets(buf, sizeof(buf), fp);
            std::print("First Line: {}", buf);
        }
    }

    // ===========================================================================
    // Wrapping Win32 Handles

    // stateless callable object to release Win32 handles
    struct HANDLE_Deleter
    {
        void operator() (HANDLE handle) const
        {
            if (handle != INVALID_HANDLE_VALUE) {
                ::CloseHandle(handle);
            }
        }
    };

    using HANDLE_UniquePtr = std::unique_ptr<void, HANDLE_Deleter>;

    HANDLE_UniquePtr make_Win32_HANDLE(HANDLE handle)
    {
        if (handle == INVALID_HANDLE_VALUE or handle == nullptr) {
            return HANDLE_UniquePtr{ nullptr };
        }

        return HANDLE_UniquePtr{ handle };
    }

    void unique_pointer_07()
    {
        const auto* fileName{ L"..\\GeneralSnippets\\UniquePtr\\UniquePtr.cpp" };

        HANDLE  hFile = ::CreateFile(
            fileName,                                       // file to open
            GENERIC_READ,                                   // open for reading
            FILE_SHARE_READ,                                // share for reading
            NULL,                                           // default security
            OPEN_EXISTING,                                  // existing file only
            FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED,   // normal file
            NULL
        );

        HANDLE_UniquePtr uniquePtr{ make_Win32_HANDLE(hFile) };

        if (!uniquePtr) {
            return;
        }
        else {

            char buffer[512] = { 0 };
            OVERLAPPED ol = { 0 };

            if (::ReadFileEx(hFile, buffer, sizeof(buffer) - 1, &ol, NULL) == 0) {
                std::println("Done.");
                return;
            }
            else
            {
                std::println("First part of File:");
                std::println("{}", buffer);
            }
        }
    }
}

// =====================================================================================

void main_unique_ptr()
{
    unique_pointer_01();     // getting started
    unique_pointer_02();     // interaction with functions/methods
    unique_pointer_03();     // accessing the allocated memory does not necessarily require the smart pointer
    unique_pointer_04();     // support of arrays
    unique_pointer_05();     // Source Sink Pattern
    unique_pointer_06();     // wrapping Resource Handles
    unique_pointer_07();     // wrapping Win32 Handles
}

// =================================================================================
// End-of-File
// =================================================================================
