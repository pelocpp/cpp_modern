// =====================================================================================
// RAII01.cpp
// =====================================================================================

module modern_cpp:raii;

import std;
import dummy;

namespace {

    template <typename TFinalizer>
    class RAII {
    public:
        // c'tor
        explicit RAII(TFinalizer finalizer)
            : m_finalizer{ std::move(finalizer) }
        {
        }

        // d'tor
        ~RAII() {
            m_finalizer();
        }

        // prevent copy / move semantics
        RAII(const RAII&) = delete;
        RAII& operator= (const RAII&) = delete;

        RAII(RAII&&) = delete;
        RAII& operator= (RAII&&) = delete;

    private:
        TFinalizer m_finalizer;
    };

    void raii_01()
    {
        {
            Dummy* ptr = new Dummy{ 1 };

            RAII raii{ [&] { delete ptr; } };
        }

        std::cout << "Done." << std::endl;
    }

    void raii_02()
    {
        // test RAII idiom upon a loop break
        do {
            Dummy* ptr = new Dummy{ 1 };

            RAII raii{ [&] { delete ptr; } };

            break;
        } while (false);

        std::cout << "Done." << std::endl;
    }

    void raii_03()
    {
        // test RAII idiom upon exception being thrown
        try {
            Dummy* ptr = new Dummy{ 1 };

            RAII raii{ [&] { delete ptr; } };

            throw 99;
        }
        catch (int n) {
            std::cout << "Exception " << n << " occurred!" << std::endl;
        }

        std::cout << "Done." << std::endl;
    }

    void raii_04()
    {
        // test RAII idiom with two encapsulated resources:
        // Note order of destructor calls

        {
            Dummy* ptr1 = new Dummy{ 1 };
            RAII raii1{ [&] { delete ptr1; } };

            Dummy* ptr2 = new Dummy{ 2 };
            RAII raii2{ [&] { delete ptr2; } };
        }

        std::cout << "Done." << std::endl;
    }

    template <typename TFinalizer>
    class RAIIContainer
    {
    public:
        explicit RAIIContainer(TFinalizer finalizer)
            : m_finalizer{ std::move(finalizer) }
        {}

    private:
        RAII<TFinalizer> m_finalizer;
    };

    void raii_05()
    {
        Dummy* ptr = new Dummy{ 1 };

        {
            RAIIContainer cont{ [&] { delete ptr; } };   // anonymous cleanup lambda
        }

        ptr = new Dummy{ 2 };

        {
            auto cleanup = [&] { delete ptr; };          // named cleanup lambda
            RAII raii{ cleanup };
        }

        std::cout << "Done." << std::endl;
    }
}

void main_raii()
{
    raii_01();
    raii_02();
    raii_03();
    raii_04();
    raii_05();
}

// =====================================================================================
// End-of-File
// =====================================================================================
