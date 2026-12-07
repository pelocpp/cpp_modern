# Klasse `std::array`, Hilfsfunktion `std::to_array` und Hilfsklasse `std::span`

[Zurück](../../Readme.md)

---

[Quellcode](Array.cpp)

---

## Inhalt

  * [Allgemeines](#link1)
  * [&bdquo;*Non-Owning*&rdquo; Objekte](#link4)

---

## Allgemeines <a name="link1"></a>

Die Klasse `std::array` stellt im Prinzip eine dünne Hülle um ein Array im C-Stil dar.

Die Verwendung der Klasse `std::array` anstelle eines C-Stil Arrays bietet eine Reihe von Vorteilen:


### 1 Komfortable Initialisierung

`std::array` unterstützt verschiedene Möglichkeiten der Initialisierung:

- Default-Initialisierung.
- Wertinitialisierung (Nullinitialisierung bei fundamentalen Datentypen).
- Aggregat-Initialisierung.
- Class Template Argument Deduction (CTAD).

Beispiel:

```cpp
std::array<int, 5> arr1{};
std::array<int, 5> arr2{ 1, 2, 3, 4, 5 };
std::array arr3{ 1, 2, 3, 4, 5 };  // CTAD
```

Dies macht die Initialisierung ausdrucksstark und komfortabel.

### 2 Zuweisungen werden unterstützt

Im Gegensatz zu C-Style-Arrays unterstützt `std::array` Zuweisungen mithilfe des Zuweisungsoperators.

```cpp
std::array<int, 5> arr1;
std::array<int, 5> arr2;

arr1 = { 1, 2, 3, 4, 5 };
arr2 = arr1;
```

Vorteile:

- Direkte Zuweisung von Arrays.
- Zuweisung mithilfe von Initializer-Listen.
- Elementweises Kopieren oder Verschieben.
- Kein `std::copy` erforderlich, wenn ein Array einem anderen Array zugewiesen werden soll.

Zu beachten ist, dass die Größen und Elementtypen kompatibel sein müssen.

### 3 Eingebaute Vergleichsoperatoren

`std::array` unterstützt Vergleichsoperatoren.

```cpp
std::array<int, 3> arr1{ 1, 2, 3 };
std::array<int, 3> arr2{ 1, 2, 3 };

bool equal = (arr1 == arr2);  // true
```

Der Vergleich erfolgt elementweise.

Bei C-Style-Arrays werden nach der impliziten Umwandlung in Zeiger die Adressen verglichen, nicht die Inhalte der Arrays.

Dies ist ein besonders wichtiger Vorteil, da dadurch unerwartetes Verhalten vermieden wird.

### 4 Zugriff auf Elemente mit Bereichsprüfung

`std::array` bietet verschiedene Möglichkeiten, auf Elemente zuzugreifen:

| Zugriffsmethode | Bereichsprüfung |
|---|---|
| `operator[]` | Nein |
| `at()` | Ja |
| `std::get<N>()` | Indexprüfung zur Compile-Zeit |

Beispiele:

```cpp
arr[2];           // Keine Bereichsprüfung
arr.at(2);        // Bereichsprüfung zur Laufzeit
std::get<2>(arr); // Indexprüfung zur Compile-Zeit
```

Vorteile:

- Erkennung ungültiger Indizes zur Laufzeit mithilfe von `at()`.
- Prüfung zur Compile-Zeit bei Verwendung von `std::get<N>()` mit einem konstanten Index.
- Bessere Möglichkeiten, Programmierfehler frühzeitig zu erkennen.

### 5 Komfortabler Zugriff auf Array-Eigenschaften und Elemente

`std::array` stellt verschiedene nützliche Member-Funktionen zur Verfügung:

- `size()` – Anzahl der Elemente.
- `empty()` – gibt an, ob das Array leer ist.
- `front()` – Zugriff auf das erste Element.
- `back()` – Zugriff auf das letzte Element.
- `data()` – Zugriff auf den zugrunde liegenden Speicherbereich der Elemente.
- `fill()` – weist allen Elementen denselben Wert zu.

Beispiel:

```cpp
std::array<int, 5> arr{ 1, 2, 3, 4, 5 };

arr.fill(123);

std::println("Size: {}", arr.size());
std::println("First: {}", arr.front());
std::println("Last: {}", arr.back());
```

C-Style-Arrays stellen diese Member-Funktionen nicht zur Verfügung.

### 6 Unterstützung von range-based for-Schleifen

Sowohl C-Style-Arrays als auch `std::array` unterstützen range-based for-Schleifen.

Allerdings bietet `std::array` zusätzlich eine einheitliche Schnittstelle zu anderen Containern der Standardbibliothek.

```cpp
for (const auto& elem : arr) {
    std::println("{}", elem);
}
```

Dies ist besonders nützlich bei der Arbeit mit generischem Code.

### 7 Komfortable Verwendung als Funktionsparameter

`std::array` kann als Referenz an Funktionen übergeben werden.

```cpp
void print(const std::array<int, 5>& arr);
```

Darüber hinaus ermöglichen Templates, Funktionen zu schreiben, die Arrays unterschiedlicher Elementtypen und Größen akzeptieren:

```cpp
template<typename T, std::size_t Length>
void print(const std::array<T, Length>& arr);
```

Vorteile:

- Die Array-Größe ist Bestandteil des Typs.
- Ein zusätzlicher Größenparameter ist nicht erforderlich.
- Der Compiler kennt den Elementtyp und die Größe des Arrays.
- Generische Funktionen können mit unterschiedlichen Array-Größen arbeiten.

### 8 Komfortable mehrdimensionale Arrays

`std::array` unterstützt mehrdimensionale Arrays durch Verschachtelung mehrerer `std::array`-Instanzen.

```cpp
std::array<std::array<int, 3>, 3> matrix{
    {
        { 1, 2, 3 },
        { 4, 5, 6 },
        { 7, 8, 9 }
    }
};
```

Vorteile:

- Eindeutig definierte Dimensionen.
- Natürlicher Zugriff mit `[][]`.
- Unterstützung von range-based for-Schleifen.
- Übergabe an Funktionen möglich.
- Typsichere Darstellung mehrdimensionaler Daten.

### 9 Arrays mit Objekten

`std::array` kann Objekte beliebiger Typen speichern, sofern die Elemente die entsprechenden Anforderungen an Initialisierung und Operationen erfüllen.

```cpp
std::array<Employee, 2> employees{
    Employee{ 12345, "Sepp", "Engineer", 987654321 },
    Employee{ 54321, "Hans", "Manager", 123456789 }
};
```

Vorteile:

- Unterstützung benutzerdefinierter Datentypen.
- Unterstützung nicht-trivialer Konstruktoren und Destruktoren.
- Natürliche Verwendung mit Structured Bindings.
- Nahtlose Integration in das C++-Typsystem.

Natürlich können auch C-Style-Arrays Objekte enthalten. Der Vorteil liegt hier in den zusätzlichen Funktionalitäten, die `std::array` bietet.

### 10 Rückgabe von Arrays aus Funktionen

Ein besonders wichtiger Vorteil besteht darin, dass `std::array` direkt als Rückgabewert von Funktionen verwendet werden kann.

```cpp
std::array<int, 3> createArray()
{
    return { 1, 2, 3 };
}
```

Vorteile:

- Keine Zeiger erforderlich.
- Keine dynamische Speicherallokation erforderlich.
- Kein Risiko, einen Zeiger auf ein lokales Array zurückzugeben.
- Das zurückgegebene Objekt besitzt seine Elemente selbst.
- Die Rückgabe per Wert ist dank Compiler-Optimierungen und Move-Semantik effizient.

Dies ist eine wesentliche Verbesserung gegenüber herkömmlichen C-Style-Arrays.

### 11 Konvertierung von C-Style-Arrays mithilfe von `std::to_array`

C++20 führte `std::to_array` ein.

Damit lässt sich komfortabel ein `std::array` aus einem C-Style-Array oder einer Initializer-Liste erzeugen.

C++20 führt eine neue Funktion namens `std::to_array` ein (definiert in der Include-Datei `<array>`).
Sie konvertiert ein bestimmtes Array im C-Stil in ein `std::array`-Objekt.
Die Funktion funktioniert nur für eindimensionale Arrays. 

Im Zusammenspiel mit *CTAD* (*Class Template Argument Deduction*) kann man bei
der Definition des `std::array`-Objekts die Template Parameter weglassen, vor allem die
bisweilen lästige Angabe der Feldlänge.






```cpp
int numbers[]{ 1, 2, 3, 4, 5 };

auto arr = std::to_array(numbers);
```

Vorteile:

- Komfortable Migration von C-Style-Arrays.
- Automatische Ermittlung des Elementtyps und der Array-Größe.
- Die Array-Dimensionen müssen nicht manuell angegeben werden.

### 12 Integration mit `std::span`


Die Klasse `std::span` stellt eine Hilfestellung dar, wenn man `std::array`-Objekte an Funktionen übergeben möchte.
Für ein `std::array`-Objekt muss man den Typ und die Anzahl der Elemente im Array als Template-Parameter angeben.
Der Typ der Elemente ist eher nicht das Problem, aber die Länge: Theoretisch müsste man pro Anzahl der Elemente im Array
eine separate Funktion definieren:

```cpp
void print(const std::array<int, 1>& myArray);
void print(const std::array<int, 2>& myArray);
void print(const std::array<int, 3>& myArray);
...
```

Das wird kompliziert!
Die Hilfsklasse `std::span` (eingeführt in C++20) stellt hier eine Abhilfe dar, da sie es ermöglicht,
eine einzige Funktion zu schreiben, die sogar mit Vektoren, Arrays im C-Stil
und eben `std::array`-Objekten beliebiger Größe funktioniert.

Ein `std::span`-Objekt besitzt nur einen Zeiger auf das erste Element des Datenbereichs
und eine Information über die Anzahl der Elemente:

```cpp
template<typename T>
class span {
    T*          m_data;
    std::size_t m_count;
public:
    ...
};
```

Der Trick bzgl. der Länge des Datenbereichs besteht darin, dass die `std::span`-Klasse
zahlreiche Konstruktoren besitzt, die die Länge des Datenbereichs jeweils zur Laufzeit ermitteln
und in einer Instanzvariablen (hier: `m_count`) ablegen.


Deine Beispiele zeigen außerdem einen wichtigen Aspekt von modernem C++: `std::array` lässt sich nahtlos mit `std::span` kombinieren.

```cpp
void printArray(std::span<const int> values)
{
    for (const auto& elem : values) {
        std::println("{}", elem);
    }
}
```

Dieselbe Funktion kann folgende Typen akzeptieren:

- C-Style-Arrays.
- `std::array`.
- `std::vector`.

Vorteile:

- Eine gemeinsame Funktionsschnittstelle für unterschiedliche zusammenhängende Container.
- Zeiger und Größe müssen nicht separat übergeben werden.
- Range-based for-Schleifen können verwendet werden.
- Komfortabler Zugriff auf die Anzahl der Elemente und deren Gesamtgröße in Bytes.
- Unterstützung schreibgeschützter Views mithilfe von `std::span<const T>`.

Streng genommen handelt es sich hierbei um Vorteile von `std::span` und nicht von `std::array` selbst.
Dennoch sind sie relevant, wenn man die Vorteile moderner C++-Arrays betrachtet.


---

## &bdquo;*Non-Owning*&rdquo; Objekte <a name="link2"></a>

Die Zeigervariable `m_data` ist nur solange gültig, wie der Datenbereich existiert.
Lebt das `std::span`-Objekt länger als der Datenbereich, stoßen wir auf *UB* (*Undefined Behaviour*).

Man spricht in Bezug auf das `std::span`-Objekt von einem
so genannten &bdquo;*Non-Owning*&rdquo; Container.

*Beachte*:
Im Gegensatz zur Klasse `std::string_view` (ebenfalls eine &bdquo;*Non-Owning*&rdquo; Klasse), die eine schreibgeschützte Ansicht
einer Zeichenfolge bereitstellt,
kann ein `std::span`-Objekt Lese- und Schreibzugriff auf die zugrunde liegenden Elemente ermöglichen.

Wenn also ein Element in einem `std::span`-Objekt geändert wird,
wird tatsächlich das Element im zugrunde liegenden Datenbereich geändert.

Wenn Änderungen im Datenbereich nicht gewünscht sind, kann man ein `std::span`-Objekt mit `const`-Elementen erstellen.
Beispielsweise besteht für die nachfolgende Funktion `print` keine Möglichkeit zur Änderung
eines ihrer Elemente im Datenbereich.

```cpp
01: void printArray(std::span<const int> values) {
02: 
03:     std::println("Number of elements: {}", values.size());
04:     std::println("Size of span:       {}", values.size_bytes());
05: 
06:     for (const auto elem : values) {
07:         std::println("{}", elem);
08:     }
09:     std::println();
10: }
```

---

[Zurück](../../Readme.md)

---
