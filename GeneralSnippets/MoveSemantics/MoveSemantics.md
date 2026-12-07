# Verschiebe-Semantik / *Move Semantics*

[Zurück](../../Readme.md)

---

[Quellcode 1 - Allgemeines Beispiel](MoveSemantics.cpp)<br />
[Quellcode 2 - Kopieren oder Verschieben bei Konstruktor-Argumenten](MoveSemantics_Constructors.cpp)<br />

---

## Inhalt

  * [Allgemeines](#link1)
  * [Realisierung](#link2)
  * [Notwendigkeit des Schlüsselworts `noexcept`](#link3)
  * [Rule of Three, Rule of Five, Rule of Zero](#link4)
  * [Kopieren oder Verschieben? Konstruktor-Argumente in modernem C++](#link5)

---

## Allgemeines <a name="link1"></a>

Die Erweiterung einer Klasse von der Kopier-Konstruktion (dies schließt den Kopier-Konstruktor und
den Zuweisungsoperator ein) hin zur Verschiebe-Konstruktion (dies wiederum 
schließt den Verschiebe-Konstruktor und
die Verschiebe-Wertzuweisung ein) kann dem dazugehörigen Quellcode entnommen werden.

*Ausschnitt*:

```cpp
01: BigData::BigData(BigData&& data) noexcept {  // move c'tor
02: 
03:     m_data = data.m_data;   // shallow copy
04:     m_size = data.m_size;
05:     data.m_data = nullptr;  // reset source object, ownership has been moved
06:     data.m_size = 0;
07: }
```

Man beachte, dass das Objekt `data` &ndash; also das durch eine Referenz / einen Aliasnamen
an den verschiebenden Konstruktor übergebene Objekt &ndash; sich *nach* nach dem Methodenaufruf
in dem so genannten &bdquo;*Moved-From*&rdquo;-Zustand befindet.

An einem Objekt im &bdquo;*Moved-From*&rdquo;-Zustand lassen sich alle vorhandenen Methoden aufrufen,
es kommt nicht zu einem Absturz &ndash; aber vermutlich auch nicht zu den Ergebnissen,
die man erwartet hätte.

An einem Objekt im &bdquo;*Moved-From*&rdquo;-Zustand lassen sich zwei Vorgänge durchführen:

  * Man kann es zerstören
  * Man kann es neu zuweisen

---

## Realisierung <a name="link2"></a>

Prinzipiell kann die Move-Semantik auf dreierlei Weisen realisiert werden:

  * *Straightforward*, also Realisierung ohne direktes Entwurfsmuster,
  * mit zwei Hilfsmethoden `cleanup` und `moveFrom` - so genannte *Primitive* / minimalistisches Entwurfsmuster oder
  * auf Basis des [*Copy-Swap*-Idioms](../../GeneralSnippets/CopySwapIdiom/CopySwapIdiom.md).

---

## Notwendigkeit des Schlüsselworts `noexcept` <a name="link3"></a>


Man beachte die Notwendigkeit des Schlüsselworts `noexcept` bei der Definition
des Move-Konstruktors.

Das folgende Beispiel führt zu unterschiedlichen Ausführungen in Abhängigkeit vom 
Vorhandensein des `noexcept`-Schlüsselworts:

```cpp
01: void test() {
02: 
03:     std::vector<BigData> vec;
04:     vec.push_back(BigData(10, 1));
05:     vec.push_back(BigData(20, 2));
06: }
```

*Ausgabe*:

```
move c'tor
move c'tor
move c'tor
```

oder


```
move c'tor
move c'tor
copy c'tor
```

Fehlt das `noexcept`-Schlüsselwort, verwendet das STL-Containerobjekt vom Typ `std::vector`
den Kopierkonstruktor, wenn intern der Datenpuffer neu auszurichten ist!

---

## &bdquo;Rule of Three&rdquo;, &bdquo;Rule of Five&rdquo; und &bdquo;Rule of Zero&rdquo;  <a name="link4"></a>

*Rule of Three*:

  * Copy constructor: `X(const X&)`
  * Copy assignment: `X& operator=(const X&)`
  * Destructor: `~X()`

*Rule of Five*:

  * Copy constructor: `X(const X&)`
  * Copy assignment: `X& operator=(const X&)`
  * Move constructor: `X(X&&) noexcept`
  * Move assignment: `X& operator=(X&&) noexcept`
  * Destructor: `~X()`

*Rule of Zero*:

  * Es dürfen keine Zeiger vorhanden sein, die mit `new` allokiert wurden.
  * Verwenden Sie Container Klassen der STL.
  * Verwenden Sie *Smart Pointer* Variablen.

In diesen Fällen benötigt man keine Realisierung der *Rule of Three* oder *Rule of Five*,
da der Compiler an Hand der Standardklassen die für diese Klassen passenden Kopier- und Verschiebeoperationen
generiert. Deklarieren oder definieren Sie dann keine Operationen der *Rule of Three* oder *Rule of Five* für Ihre Klasse.

---

## Kopieren oder Verschieben? Konstruktor-Argumente in modernem C++ <a name="link5"></a>

Mit der Technik des Verschiebens lassen sich Konstruktoren mit Parametern, die nach der Übergabe im Objekt gespeichert werden (&bdquo;Sink&rdquo;-Parameter),
neu schreiben:

An Stelle von beispielsweise

```cpp
01: class Contact
02: {
03: private:
04:     std::string m_name;
05:     std::size_t m_number;
06: 
07: public:
08:     Contact() : m_name{}, m_number{} {}
09: 
10:     Contact(const std::string& name, std::size_t number)
11:         : m_name{ name }, m_number{ number }
12:     {}
13: 
14:     const auto& getName() const { return m_name; }
15:     auto getMobileNumber() const { return m_number; }
16: };
```

kann man nun auch 


```cpp
01: class Contact
02: {
03: private:
04:     std::string m_name;
05:     std::size_t m_number;
06: 
07: public:
08:     Contact() : m_name{}, m_number{} {}
09: 
10:     Contact(std::string name, std::size_t number)
11:         : m_name{ std::move(name) }, m_number{ number }
12:     {}
13: 
14:     const auto& getName() const { return m_name; }
15:     auto getMobileNumber() const { return m_number; }
16: };
```

schreiben. Warum der neue Stil funktioniert?


  * **Lvalue**-Argument &ndash; `Contact c{ n, 1 }`:<br />`name` wird mittels Kopierkonstruktor aus `n` erstellt und anschließend in `m_name` verschoben (`std::move`).<br />Kosten: 1 Kopie + 1 Verschiebung.
  * **Rvalue**-Argument &ndash; `Contact c{ "Sepp", 1 }` oder `std::move(n)`:<br />`name` wird mittels Verschiebekonstruktor erstellt und anschließend in `m_name` verschoben.<br />Kosten: 2 Verschiebungen, keine Kopie.

Bei der alten Variante mit `const std::string&` wird ein *Rvalue* dennoch in `m_name` kopiert;
temporäre Objekte werden also nicht effizient genutzt.
Der neue Stil erfordert im *Lvalue*-Fall eine zusätzliche (kostengünstige) Verschiebung, bietet dafür aber im *Rvalue*-Fall einen deutlichen Vorteil.
Zudem ist nur ein einziger Konstruktor erforderlich, anstatt zwei Überladungen (`const T&` und `T&&`).

*Bemerkung*:<br />
Orientieren Sie sich an folgender Faustregel:<br />
Verwenden Sie „Pass-by-Value“ (Übergabe als Wert) in Kombination mit `std::move`, wenn:<br />
  * der Parameter gespeichert oder weiterverwendet wird (z. B. bei der Initialisierung von Membervariablen, beim Hinzufügen zu einem Container oder in Setter-Methoden), und
  * der Typ kostengünstig verschoben werden kann (z. B. `std::string`, `std::vector`, `std::unique_ptr`, ...).

Wenden Sie die Regel **nicht** an, wenn:<br />
  * Parameter nur gelesen, aber nicht gespeichert werden, zum Beispiel:<br />
    `bool contains(const std::string& text) const;`        // keine Kopie erforderlich
  * Bedingtes Speichern:<br />Wenn die Funktion das Argument nur manchmal speichert, führt die Übergabe als Wert (*by value*) immer zu einer Kopie &ndash; selbst dann, wenn das Argument gar nicht gespeichert wird:<br />
    `void addIfValid(std::string s);` // erzeugt bei *Lvalue*-Werten eine Kopie, auch wenn das Argument verworfen wird
  * Bei **nicht** kopierbaren Typen (wie `std::unique_ptr`) drückt die Übergabe als Wert aus: &bdquo;Ich übernehme den Besitz&rdquo;:
    `Widget(std::unique_ptr<Impl> impl) : m_impl{ std::move(impl) } {}`

---

[Zurück](../../Readme.md)

---
