// =====================================================================================
// TemplatesClassBasics02.cpp // Class Templates Basics 02
// =====================================================================================

module modern_cpp:templates_class_basics;

import std;

import :my_array;        // demonstrating 'Templates Inclusion Model'
import :another_array;   // demonstrating 'Templates Explicit Instantiation Model'

namespace {

    namespace ClassTemplatesBasics_02 {

        // --------------------------------------------------------------------
        // Simple Class Template Definition
        namespace ClassTemplatesBasics_Intro_01 {

            template <typename T>
            class MyContainer
            {
            private:
                T m_data;

            public:
                MyContainer() : m_data{} {}
                T getData() const { return m_data; }
                void setData(const T& data) { m_data = data; }
            };

            // explicit class template instantiation
            template class MyContainer<float>;

            void templates_class_basics_01_01() {
                MyContainer<double> container;
                container.setData(123.456);
                double value = container.getData();
                std::cout << value << std::endl;
            }

            // implicit instantiation of MyContainer<double>
            void templates_class_basics_01_02() {
                MyContainer<double> container;
            }

            void templates_class_basics_01()
            {
                templates_class_basics_01_01();
                templates_class_basics_01_02();
            }
        }

        // --------------------------------------------------------------------
        // Class Templates with several formal parameters
        namespace ClassTemplatesBasics_Intro_02 {

            template <typename T, typename U>
            class MyPair
            {
            public:
                T m_data_01;
                U m_data_02;

            public:
                MyPair(const T& data_01, const U& data_02)
                    : m_data_01{ data_01 }, m_data_02{ data_02 } {}

                void print(std::ostream& os) {
                    os << m_data_01 << " : " << m_data_02 << std::endl;
                }
            };

            void templates_class_basics_02() {
                MyPair<std::string, double> averageTemperature{ "March", 5.5 };
                averageTemperature.print(std::cout);
            }
        }

        // --------------------------------------------------------------------
        // Definition of methods of class template (inside / outside class)
        namespace ClassTemplatesBasics_Intro_03 {

            template <typename T>
            class MyContainer
            {
            private:
                T m_data;

            public:
                MyContainer();
                T getData() const;
                void setData(const T& data);
            };

            template <typename T>
            MyContainer<T>::MyContainer() : m_data{} {}

            template <typename T>
            T MyContainer<T>::getData() const {
                return m_data;
            }

            template <typename T>
            void MyContainer<T>::setData(const T& data) {
                m_data = data;
            }

            void templates_class_basics_03() {
                MyContainer<double> container;
                container.setData(654.321);
                double value = container.getData();
                std::cout << value << std::endl;
            }
        }

        // --------------------------------------------------------------------
        // Overriding (Specialization) of a single method from a class template
        namespace ClassTemplatesBasics_Intro_04 {

            template <typename T>
            class MyContainer
            {
            private:
                T m_data;

            public:
                MyContainer() : m_data{} {}
                T getData() const { return m_data; }
                void setData(const T& data) { m_data = data; }
            };

            template <>
            void MyContainer<std::string>::setData(const std::string& data) {
                m_data = "[" + data + "]";
            }

            void templates_class_basics_04() {
                MyContainer<std::string> container;
                container.setData("I love C++ Templates :)");
                std::string data = container.getData();
                std::cout << data << std::endl;

                MyContainer<int> anotherContainer;
                anotherContainer.setData(123);
                int value = anotherContainer.getData();
                std::cout << value << std::endl;
            }
        }

        // --------------------------------------------------------------------
        // Member Function Templates
        namespace ClassTemplatesBasics_Intro_05 {

            class Printer {
            private:
                std::ostream& m_target;

            public:
                explicit Printer(std::ostream& target) : m_target{ target } {}

                template<typename T>
                Printer& print(const T& arg) {
                    m_target << arg;
                    return *this;
                }
            };

            void templates_class_basics_05() {

                Printer normalPrinter{ std::cout };
                normalPrinter.print(123).print(" --> ").print(123.456).print("\n");

                Printer errorPrinter{ std::cerr };
                errorPrinter.print(654.321).print(" <== ").print(123).print("\n");
            }
        }

        namespace ClassTemplatesBasics_Intro_06 {

            template <typename T, std::size_t DIM>
            class FixedVector
            {
            private:
                T m_data[DIM];

            public:
                FixedVector() : m_data{} {}

                std::size_t size() { return DIM; }

                void set(std::size_t idx, const T& elem) { m_data[idx] = elem; }

                T get(std::size_t idx) const { return m_data[idx]; }

                void print(std::ostream& os) {
                    for (const auto& elem : m_data) {
                        os << elem << ' ';
                    }
                    os << '\n';
                }
            };

            void templates_class_basics_06_01() {

                FixedVector<int, 5> vec;

                for (std::size_t n{}; n < vec.size(); ++n) {
                    vec.set(n, 2 * static_cast<int>(n));
                }

                vec.print(std::cout);
            }

            void templates_class_basics_06_02() {

                using namespace ClassTemplatesBasics_02::ClassTemplatesBasics_Intro_01;

                MyContainer<int> cont_1;
                MyContainer<int> cont_2;        // cont_1 and cont_2 have same type
                FixedVector<int, 10> vector_1;
                FixedVector<int, 20> vector_2;  // vector_1 und vector_2 have different types !!!

                // vector_1 = vector_2;         // Error: binary '=': no operator found
            }

            void templates_class_basics_06()
            {
                templates_class_basics_06_01();
                templates_class_basics_06_02();
            }
        }

        // Template Template-Parameter
        namespace ClassTemplatesBasics_Intro_07 {

            template <template <typename> class Container>
            class DoubleDataCollector
            {
            private:
                Container<double> m_collectedData;  // an arbitrary container is used
            public:
                // ...
            };

            template <typename T, template <typename> class Container>
            class GenericDataCollector
            {
            private:
                Container<T> m_collectedData;  // an arbitrary container is used
            public:
                // ...
            };

            void templates_class_basics_07() {

                using namespace ClassTemplatesBasics_02::ClassTemplatesBasics_Intro_01;

                DoubleDataCollector<MyContainer>         dc{};
                GenericDataCollector<float, MyContainer> gdc{};
            }
        }

        // Default Template-Parameter
        // Alias Templates
        namespace ClassTemplatesBasics_Intro_08 {

            template <typename T = int, std::size_t DIM = 10>
            class FixedVector
            {
            private:
                T m_data[DIM];

            public:
                FixedVector() : m_data{} {}

                std::size_t size() { return DIM; }

                void set(std::size_t idx, const T& elem) { m_data[idx] = elem; }

                T get(std::size_t idx) const { return m_data[idx]; }

                void print(std::ostream& os) {
                    for (const auto& elem : m_data) {
                        os << elem << ' ';
                    }
                    os << '\n';
                }
            };

            void templates_class_basics_08_01() {

                FixedVector vec1;
                FixedVector<> vec2;
                FixedVector<double> vec3;
                FixedVector<bool, 10> vec4;

                vec1.print(std::cout);
                vec2.print(std::cout);
                vec3.print(std::cout);
                vec4.print(std::cout);
            }

            template <std::size_t MAX>
            using FixedIntVector = FixedVector<int, MAX>;

            void templates_class_basics_08_02() {

                FixedIntVector<100> vec;
            }

            void templates_class_basics_08()
            {
                templates_class_basics_08_01();
                templates_class_basics_08_02();
            }
        }

        // demonstrating 'Templates Inclusion Model'
        void templates_class_basics_09() {

            using namespace ClassTemplatesBasics;

            MyArray<int, 10> array;

            for (std::size_t i = 0; i != 10; ++i) {
                array[i] = static_cast<int>(2 * i);
            }

            array.print();
        }

        // demonstrating 'Templates Explicit Instantiation Model'
        void templates_class_basics_10() {

            using namespace ClassTemplatesBasics;

            AnotherArray<double, 5> array;
            for (std::size_t i = 0; i != 5; ++i) {
                array[i] = 2.0 * i + 0.5;
            }
            array.print();

            AnotherArray<double, 5> array2;
            // AnotherArray<double, 10> array3;  // does NOT compile !!! see explicit instantiated classes !!!
        }
    }
}

void main_templates_class_basics_02()
{
    ClassTemplatesBasics_02::ClassTemplatesBasics_Intro_01::templates_class_basics_01();
    ClassTemplatesBasics_02::ClassTemplatesBasics_Intro_02::templates_class_basics_02();
    ClassTemplatesBasics_02::ClassTemplatesBasics_Intro_03::templates_class_basics_03();
    ClassTemplatesBasics_02::ClassTemplatesBasics_Intro_04::templates_class_basics_04();
    ClassTemplatesBasics_02::ClassTemplatesBasics_Intro_05::templates_class_basics_05();
    ClassTemplatesBasics_02::ClassTemplatesBasics_Intro_06::templates_class_basics_06();
    ClassTemplatesBasics_02::ClassTemplatesBasics_Intro_07::templates_class_basics_07();
    ClassTemplatesBasics_02::ClassTemplatesBasics_Intro_08::templates_class_basics_08();
    ClassTemplatesBasics_02::templates_class_basics_09();
    ClassTemplatesBasics_02::templates_class_basics_10();
}

// =====================================================================================
// End-of-File
// =====================================================================================
