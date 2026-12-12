// =====================================================================================
// TemplatesSpecialization.cpp // Template Specialization
// =====================================================================================

module modern_cpp:templates_specialization;

import std;

namespace {

    namespace TemplateSpecialization {

        // Explicit Template Specialization
        namespace ClassTemplates_ExplicitTemplateSpecialization {

            template<typename T>
            class GenericSorter
            {
            public:
                static void sort(std::vector<T>&) { /* ... */ }
            };

            template<>
            class GenericSorter<char>
            {
            public:
                static void sort(std::vector<char>&) { /* ... */ }
            };

            void templates_specialization()
            {
                std::vector<int>  intVector;
                std::vector<char> charVector;

                GenericSorter<int>::sort(intVector);    // calls sort<std::vector<int>&>
                GenericSorter<char>::sort(charVector);  // calls specialized sort<std::vector<char>&>
            }
        }

        // Partial Template Specialization
        namespace ClassTemplates_PartialTemplateSpecialization {

            template<typename T>
            class GenericSorter
            {
            public:
                static void sort(std::vector<T>&) { /* ... */ }
            };

            template<typename T>
            class GenericSorter<T*>
            {
            public:
                static void sort(std::vector<T*>&) { /* ... */ }
            };

            void templates_specialization()
            {
                std::vector<int> intVector;
                std::vector<int*> pointerVector;

                GenericSorter<int>::sort(intVector);       // calls sort<std::vector<int>&>
                GenericSorter<int*>::sort(pointerVector);  // calls specialized sort<std::vector<int*>&>
            }
        }
    }
}

void main_templates_specialization()
{
    TemplateSpecialization::ClassTemplates_ExplicitTemplateSpecialization::templates_specialization();
    TemplateSpecialization::ClassTemplates_PartialTemplateSpecialization::templates_specialization();
}

// =====================================================================================
// End-of-File
// =====================================================================================
