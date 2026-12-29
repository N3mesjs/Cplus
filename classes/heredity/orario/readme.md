# Heredity

## Polymorphism
Polymorphism is only avaible with pointers and references,
due to how c++ work.
if we have the following snipset:

```cpp
dataora p;
orario o = p; //data slicing!
```

this way if we assign the subtype to the supertype, c++ will only
assigns the values and functions that are hereditated from the orario class!
Because when we instance a variable of type class it will only have the
bytes for that type of data, so the subclass **dataorario** wont fit!

This is why it will only work with _pointers_ or _references_.

## Static and Dynamic type
```cpp
B b;
D d;

B* pb = &b;  // Tipo statico di pb: B*  |  Tipo dinamico di pb: B*
pb = &d;     // Tipo statico di pb: B*  |  Tipo dinamico di pb: D*
```
We start with an example, the static type its the type decided at compile 
time and it doesn't change, then there is the dynamic type that is decided
at **run-time**, because it can point to the subclass or to the superclass...

---

# Inheritance, Subtyping, Polymorphism, and Access Control in C++

This guide covers C++ class inheritance, the **is-a** relationship and **subtyping**, **object slicing** vs. runtime polymorphism (static vs. dynamic type), **`protected` access** and **derivation modes** (`public`, `protected`, `private`), and **private inheritance vs. composition (`has-a`)**.

---

## 1. The `is-a` Relationship and Basic Inheritance

When a new type shares everything a base type has and adds more properties or behaviors—like `dataora` (date + time) extending `orario` (time)—it models an **`is-a`** relationship: a `dataora` *is* also an `orario`.

```cpp
class orario {
private:
    int sec;
public:
    orario(int o = 0, int m = 0, int s = 0);
    int Ore() const;
    int Minuti() const;
    int Secondi() const;
    orario operator+(const orario&) const;
    bool operator==(const orario&) const;
    bool operator<(const orario&) const;
};

class dataora : public orario {
private:
    int giorno;
    int mese;
    int anno;
public:
    int Giorno() const;
    int Mese() const;
    int Anno() const;
};
```

### Terminology & Memory Layout
* **Base class (`B`)** = superclass / supertype (`orario`).
* **Derived class (`D`)** = subclass / subtype (`dataora`).
* **Memory representation:** An object of type `dataora` physically contains an **`orario` subobject** in memory, followed by its own fields (`giorno`, `mese`, `anno`).
* **Multi-level hierarchies:** You can chain inheritance—e.g., `orario` ← `dataora` ← `dataorasett` (adding `enum giorno { lun, mar, mer, gio, ven, sab, dom };`). Here `dataora` is a **direct subtype** of `orario`, while `dataorasett` is a direct subtype of `dataora` and an **indirect subtype** of `orario`.

### Four Use Cases of Inheritance
1. **Extension:** Adding new fields/methods (e.g., `dataora` extends `orario`).
2. **Specialization:** Modeling a more specific type (`QButton <: QComponent`).
3. **Redefinition:** Redefining inherited behavior (`Queue <: List`).
4. **Code reuse:** Reusing another class's implementation (`Queue` reuses `List`) — **note:** this is *not* subtyping.

---

## 2. Subtyping (Subsumption) and Implicit Conversions

Public inheritance (`is-a`) induces **subtyping** ($D <: B$): any object of a derived type `D` (direct or indirect) can be used wherever the base type `B` is expected.

C++ automatically enables three implicit **one-way** conversions from derived to base:

| Conversion | Meaning |
| :--- | :--- |
| $D \Rightarrow B$ | Extracts/copies only the `B` subobject (by value) |
| $D\& \Rightarrow B\&$ | Reference to `B` bound to a `D` object |
| $D^* \Rightarrow B^*$ | Pointer to `B` pointing to a `D` object |

```cpp
int F(orario o) { /* ... */ }
dataora d;
int i = F(d);   // OK: a dataora IS an orario

int G(dataora d) { /* ... */ }
orario o;
int j = G(o);   // ILLEGAL: an orario is NOT a dataora!
```

---

## 3. Polymorphism, Object Slicing, and Static vs. Dynamic Type

In C++, **true runtime polymorphism only works through pointers (`B*`) and references (`B&`)**, never with objects passed or assigned by value.

### Why Objects Aren't Polymorphic: Object Slicing
An `orario` variable reserves only enough bytes for `int sec`, while a `dataora` object is physically larger (`orario` + `giorno`, `mese`, `anno`).

```cpp
dataora d;
orario o = d;   // OBJECT SLICING: giorno, mese, anno are sliced off!
```

When copying by value, the compiler discards the derived-specific fields and copies **only** the `orario` subobject. No trace of `dataora` remains.

With **pointers and references**, no copy happens—the full `dataora` object stays intact in memory:

```cpp
dataora d;
orario* p = &d; // p stores only an address; d stays completely intact
orario& r = d;  // r is an alias to d; d stays completely intact
```

### Static Type vs. Dynamic Type
Because a base pointer or reference can refer to objects of different derived types during execution, it effectively has two types at the same time:

* **Static type (compile-time):** The declared type of the pointer/reference (e.g., `B* pb`). It is fixed forever at declaration.
* **Dynamic type (run-time):** The actual type of the object currently pointed to or referenced while the program runs (e.g., `D*` when pointing to a `D`). It can change at run-time.

```cpp
B b;
D d;

B* pb = &b;   // Static type of pb: B*  |  Dynamic type of pb: B*
pb = &d;      // Static type of pb: B*  |  Dynamic type of pb: D*

B* pb2 = &d;  // Static type of pb2: B* |  Dynamic type of pb2: D* (from the start)

B& rb = d;    // Static type of rb: B&  |  Dynamic type of rb: D&
```

> Note: Dynamic type is **not** determined at compile-time—it exists at **run-time** (e.g., depending on branches or user input).

---

## 4. Access Specifiers: `private`, `protected`, and `public`

### The `private` Wall
Even though a `dataora` object physically contains `orario::sec` in memory, **the `private` part of a base class is completely inaccessible to derived classes**. Inheriting from a class does *not* make you a `friend`.

```cpp
void dataora::Set2K() {
    sec = 0;       // ILLEGAL: sec is private in orario!
    giorno = 1;    // OK
    mese = 1;      // OK
    anno = 2000;   // OK
}
```

### The `protected` Level
Every class exposes three distinct interfaces to its subobject:
* **`private`:** Accessible **only** inside the base class itself (and its `friend`s). Closed to both derived classes and outside code (`main()`).
* **`protected`:** Closed to outside code (`main()`), just like `private`, but **open to derived classes** and their descendants.
* **`public`:** Open to everyone.

```cpp
class BankAccount {
private:
    int pin;          // Personal safe: ONLY BankAccount can touch it
protected:
    double balance;   // Family garage: hidden from main(), open to subclasses
public:
    BankAccount(double b, int p) : balance(b), pin(p) {}
    void deposit(double amount) { balance += amount; } // Open to everyone
};

class PremiumAccount : public BankAccount {
public:
    PremiumAccount(double b, int p) : BankAccount(b, p) {}

    void testAccess() {
        deposit(10);   // OK (public)
        balance += 50; // OK (protected: child class can access it)
        // pin = 1234; // ERROR (private in base: blocked even for children)
    }
};

int main() {
    PremiumAccount acc(100, 9999);
    acc.deposit(20);       // OK (public)
    // acc.balance = 9999; // ERROR (protected: main() is an outsider)
    // acc.pin = 0;        // ERROR (private)
}
```

> **Warning (Design Trade-off):** `protected` members still represent a **violation of information hiding**. Any subclass can directly modify `balance` (potentially breaking invariants) and becomes tightly coupled to the base class's internal representation.

---

## 5. Derivation Modes (`public`, `protected`, `private` Inheritance)

C++ reuses the same three keywords in **two completely different places**:
1. **Inside a class body:** Controls who can access a specific member.
2. **After the colon (`class Child : <mode> Parent`):** Controls how inherited members are exposed to **external code (`main()`)** and **further descendants (`Grandchild`)**.

> **Key Rule:** The derivation mode **never** blocks the direct `Child` from accessing `Parent`'s `protected` and `public` members. It acts as a **visibility ceiling** for everyone beyond `Child`.

### Visibility Matrix

| Member in Base Class | `: public` (Type inheritance) | `: protected` | `: private` (Implementation inheritance) |
| :--- | :--- | :--- | :--- |
| **`private`** | inaccessible | inaccessible | inaccessible |
| **`protected`** | `protected` | `protected` | `private` |
| **`public`** | `public` | `protected` | `private` |

*(If omitted, the default derivation is `private` for `class` and `public` for `struct`.)*

### The 1-Second Mental Rule
Along the scale **`private` < `protected` < `public`**:
1. If a member is `private` in `Parent`, it is **always inaccessible** to `Child`, `Grandchild`, and `main()`.
2. Otherwise, its new visibility inside `Child` is simply the **more restrictive** of:
   * its original visibility in `Parent`, and
   * the derivation mode after `:`.

### Effect on Subtyping
* Only **`public`** derivation preserves the base's public interface and therefore supports **subtyping** ($D^* \Rightarrow B^*$ works in external code).
* **`protected`** and **`private`** derivations hide the base's public interface, so they **do not support subtyping**—external conversions `Child* -> Parent*` are illegal. But for `protected` inside the child classes it will allow subtyping!

### Concrete Examples (`Parent` → `Child` → `Grandchild`)

Given:
```cpp
class Parent {
private:   int priv;
protected: int prot;
public:    int publ;
};
```

**Case A — `public` derivation (leaves visibility unchanged)**
```cpp
class Child : public Parent {
    void f() { prot = 1; publ = 1; } // OK (priv blocked)
};
class Grandchild : public Child {
    void g() { prot = 1; publ = 1; } // OK
};
// In main():
Child c;
c.publ = 1;      // OK
// c.prot = 1;   // ERROR
Parent* p = &c;  // OK (subtyping works)
```

**Case B — `protected` derivation (closed to `main()`, open to `Grandchild`)**
```cpp
class Child : protected Parent {
    void f() { prot = 1; publ = 1; } // OK (both become protected in Child)
};
class Grandchild : public Child {
    void g() { prot = 1; publ = 1; } // OK (still protected in Child)
};
// In main():
Child c;
// c.publ = 1;    // ERROR (now protected)
// Parent* p = &c;// ERROR (no subtyping)
```

**Case C — `private` derivation (sealed inside `Child`)**
```cpp
class Child : private Parent {
    void f() { prot = 1; publ = 1; } // OK (both become private in Child)
};
class Grandchild : public Child {
    void g() {
        // prot = 1; // ERROR (private in Child)
        // publ = 1; // ERROR (private in Child)
    }
};
// In main():
Child c;
// c.publ = 1;    // ERROR (private)
// Parent* p = &c;// ERROR (no subtyping)
```

### Multi-Level Cascade Example
```cpp
class C {
private:   int priv;
protected: int prot;
public:    int publ;
};

class D : private C   {}; // prot and publ become private in D
class E : protected C {}; // prot and publ become protected in E

class F : public D {
public:
    void fF(int i, int j) {
        // prot = i; // ILLEGAL (already private in D)
        // publ = j; // ILLEGAL (already private in D)
    }
};

class G : public E {
    void fG(int i, int j) {
        prot = i; // OK (still protected in E)
        publ = j; // OK (still protected in E)
    }
};
```

---

## 6. Private Inheritance vs. Composition (`has-a`)

As Scott Meyers notes in *Effective C++*, **private inheritance** means ***"implemented-in-terms-of"***: you reuse `B`'s implementation without inheriting its public interface or modeling an `is-a` relationship. It is purely an implementation detail, not a design hierarchy (e.g., `class Queue : private List` can reuse `List`'s methods internally to build `push()`/`pop()` while hiding `insertMiddle()` from external users).

```cpp
class Motore {
private:
    int numCilindri;
public:
    Motore(int nc) : numCilindri(nc) {}
    int getCilindri() const { return numCilindri; }
    void accendi() const {
        std::cout << "Motore a " << getCilindri() << " cilindri acceso\n";
    }
};
```

### Approach A: Composition (`has-a`)
```cpp
class Auto {
private:
    Motore mot; // Auto "has-a" Motore as a data member
public:
    Auto(int nc = 4) : mot(nc) {}
    void accendi() const {
        mot.accendi();
        std::cout << "Auto con motore a " << mot.getCilindri() << " cilindri accesa\n";
    }
};
```

### Approach B: Private Inheritance
```cpp
class Auto : private Motore { // Auto embeds Motore as a private subobject
public:
    Auto(int nc = 4) : Motore(nc) {}
    void accendi() const {
        Motore::accendi(); // Qualified to avoid infinite recursion with Auto::accendi()
        std::cout << "Auto con motore a " << getCilindri() << " cilindri accesa\n";
    }
};
```

### Similarities & Differences

**Similarities:**
1. Every `Auto` object contains a `Motore` object in memory.
2. For external users, `Auto*` is **not** implicitly convertible to `Motore*`.

**Differences:**

| Criterion | Composition (`has-a`) | Private Inheritance |
| :--- | :--- | :--- |
| **Multiple instances** (e.g., 2 engines) | Directly supported (`Motore front, rear;`) | Not straightforward (requires awkward multiple inheritance) |
| **Multiple inheritance complexity** | Avoided | Can introduce unnecessary, problematic multiple inheritance |
| **Internal `Auto*` → `Motore*` conversion** | Not possible (must pass `&mot`) | Allowed *inside* `Auto` |
| **Access to `Motore`'s `protected` members** | **No** (acts like an external user) | **Yes** |

---

## Quick Summary

| Mechanism | Relationship | Subtyping (`D* -> B*`) | `main()` sees base `public`? | `Grandchild` sees base `public`/`protected`? |
| :--- | :--- | :--- | :--- | :--- |
| `: public B` | `is-a` | Yes | Yes | Yes |
| `: protected B` | Restricted reuse | No | No | Yes (as `protected`) |
| `: private B` | `implemented-in-terms-of` | No | No | No (private in `Child`) |
| Member `B b;` | `has-a` (composition) | No | No | No (unless exposed by `Child`) |

---

## Methods redefinition | Hiding rule
Lets see an example:
```cpp
class A {
    int x=3;

    public: 
    void foo(){
        x=4;
    }
};

class B : public A {
    int x = 5;
    public:
    void foo(int num) { //redefenition of foo method
        x=num;
    }
};

int main(void) {
    A a;
    B b;

    b.foo(); //illegal
    b.foo(3); //legal
}
```

We notice that if we take a method with the same name and we modify any detail
that could be the *parameters* or the *body* the class will no longer have
access to all the methods from the **superclass** thah have the same name!

we can access these methods via scoping! heres of it works!
```cpp
int main(void){
    A a;
    B b;
    
    b.foo(3);   //x of B::x will be 3!
    b.A::foo(); //x of A::x be will become 4!

}
```

---

# Constructors, Copy Constructors, and Assignment Operators in Derived Classes (C++)

When a derived class `D` inherits from a base class `B`, every `D` object contains a **`B` subobject** in memory followed by `D`'s own data members. This guide explains how C++ builds, copies, and assigns both parts—and the classic bugs that happen when you redefine these functions without explicitly handling the base class.

---

## 1. Constructors in Derived Classes

### The 3-Step Execution Order (Always Enforced)
Whenever any constructor of `D` (directly derived from `B`) runs, C++ executes these three steps in a strict, fixed order:

1. **Base class subobject (`B`):** Calls the constructor of `B` listed in `D`'s member initializer list—or implicitly calls `B`'s **default constructor** if none is specified.
2. **`D`'s own data members:** Constructs all data members declared in `D` (regardless of `private`, `protected`, or `public`), strictly in their **declaration order inside the class**—ignoring the order written in the initializer list.
3. **Constructor body:** Runs the code inside `{ ... }` of `D`'s constructor.

> **Important:** The exact same rule applies to `B` itself (its own data members are constructed before `B`'s constructor body runs) and even to **copy constructors**, because copy constructors are still constructors.

### Implicit Default Constructor
The compiler generates a default constructor for `D` **only if you declare no constructors at all** in `D`. When invoked, it:
1. Calls `B`'s default constructor.
2. Default-constructs all of `D`'s own data members (calling the default constructor for class-type members; leaving built-in types like `int` uninitialized unless given a default member initializer).

### Example 1: Implicit vs. Explicit Base Initialization (`dataora` / `orario`)
```cpp
// Implicitly calls orario() -> orario(0, 0, 0) first
dataora::dataora() : giorno(1), mese(1), anno(2000) {}

// Explicitly passes parameters to orario(int, int, int)
dataora::dataora(int a, int me, int g, int o, int m, int s)
    : orario(o, m, s), giorno(g), mese(me), anno(a) {}

int main() {
    dataora d1;
    // d1.Ore() == 0, d1.Giorno() == 1

    dataora d2(2020, 11, 17, 11, 55, 13);
    // d2.Ore() == 11, d2.Giorno() == 17
}
```

### Example 2: Compiler-Generated Default Constructor
```cpp
#include <iostream>

class Z {
public:
    Z() { std::cout << "Z0 "; }
};

class C {
private:
    int x;
public:
    C(int z = 1) : x(z) { std::cout << "C01 "; } // acts as default constructor
};

class D : public C {
private:
    int y; // uninitialized built-in type
    Z z;
    // No constructor declared -> compiler generates default constructor
};

int main() {
    D d; // Output: C01 Z0
}
```

### Example 3: Initializer List Order vs. Actual Execution Order
```cpp
#include <iostream>

class Z {
public:
    Z()         { std::cout << "Z0 "; }
    Z(double d) { std::cout << "Z1 "; }
};

class C {
private:
    int x;
    Z w; // declared AFTER x
public:
    // Even though w is listed before x, x is initialized FIRST
    C() : w(6.28), x(8) { std::cout << x << " C0 "; }
    C(int z) : x(z)     { std::cout << x << " C1 "; }
};

class D : public C {
private:
    int y;
    Z z;
public:
    D() : y(0)                      { std::cout << "D0 "; }
    // Even though C(a) is listed LAST, C(a) still runs FIRST
    D(int a) : y(a), z(3.14), C(a)  { std::cout << "D1 "; }
};

int main() {
    D d;    std::cout << "UNO\n"; // Output: Z1 8 C0 Z0 D0 UNO
    D e(4); std::cout << "DUE";   // Output: Z0 4 C1 Z1 D1 DUE
}
```

**Step-by-step trace:**
* **`D d;` → `Z1 8 C0 Z0 D0 UNO`**
  1. `C()` runs implicitly first: initializes `x = 8`, constructs `w(6.28)` (`Z1 `), then runs body (`8 C0 `).
  2. `D`'s own members: sets `y = 0`, constructs `z()` (`Z0 `).
  3. `D()` body: prints `D0 `.
* **`D e(4);` → `Z0 4 C1 Z1 D1 DUE`**
  1. `C(4)` runs first despite being last in the list: sets `x = 4`, default-constructs `w()` (`Z0 `), then runs body (`4 C1 `).
  2. `D`'s own members: sets `y = 4`, constructs `z(3.14)` (`Z1 `).
  3. `D(int)` body: prints `D1 `.

---

## 2. Copy Constructors in Derived Classes

Writing `D e = d;` (initializing a **new** object from an existing one) calls the **copy constructor**—not `operator=`.

### Case A: Compiler-Generated Copy Constructor (Default Behavior)
If you do **not** declare a copy constructor in `D`, the compiler generates one that calls `B`'s copy constructor for the base subobject and then copies each of `D`'s own members.

```cpp
#include <iostream>

class Z {
public:
    Z()           { std::cout << "Z0 "; }
    Z(const Z& x) { std::cout << "Zc "; }
};

class C {
private:
    Z w;
public:
    C()                   { std::cout << "C0 "; }
    C(const C& x) : w(x.w){ std::cout << "Cc "; } // explicitly copies w
};

class D : public C {
private:
    Z z;
public:
    D() { std::cout << "D0 "; }
    // Copy constructor NOT redefined -> compiler-generated version used
};

int main() {
    D d;     std::cout << "UNO\n"; // Output: Z0 C0 Z0 D0 UNO
    D e = d; std::cout << "DUE";   // Output: Zc Cc Zc DUE
}
```

**Trace (grouped by class):**
* `D d;` → `[Z0 C0]` (`C::w`, then `C()` body) → `[Z0 D0]` (`D::z`, then `D()` body) → `UNO`.
* `D e = d;` → `[Zc Cc]` (`C::w` copied via `w(x.w)`, then `C(const C&)` body) → `Zc` (`D::z` copied; no `Dc` because `D`'s copy constructor is compiler-generated) → `DUE`.

### Case B: Badly Redefined Copy Constructor (Classic Bug)
As soon as you write your own copy constructor in `D`, the compiler **stops** copying the base subobject and own members automatically. If you omit them from the initializer list, their **default constructors** run instead!

```cpp
class D : public C {
private:
    Z z;
public:
    D()            { std::cout << "D0 "; }
    D(const D& x)  { std::cout << "Dc "; } // BUG: C and z are NOT copied!
};

int main() {
    D d;     std::cout << "UNO\n"; // Output: Z0 C0 Z0 D0 UNO
    D e = d; std::cout << "DUE";   // Output: Z0 C0 Z0 Dc DUE
}
```

### Case C: Properly Redefined Copy Constructor
Explicitly delegate the base subobject and each own member in the initializer list:

```cpp
D(const D& x) : C(x), z(x.z) {
    std::cout << "Dc ";
}
// Output for `D e = d;`: Zc Cc Zc Dc DUE
```

* `C(x)` works because of the implicit subtyping conversion **`const D&` → `const B&`** (passing `x` slices the view to its `C` subobject inside `C`'s copy constructor).
* Remember that the exact same trap applies inside `C` itself: omitting `: w(x.w)` in `C(const C& x)` would default-construct `w` (`Z0`) instead of copying it (`Zc`).

---

## 3. Copy Assignment Operator (`operator=`) in Derived Classes

Writing `e = d;` invokes `operator=` **only when both `e` and `d` already exist**.

> **Crucial Difference from Constructors:** If you redefine `D::operator=` and forget to call `B::operator=`, C++ does **nothing** for the base subobject—it does not even run a default operation. The base subobject in `e` simply keeps its old, stale values.

### Case A: Compiler-Generated `operator=` (Default Behavior)
When `D` does not redefine `operator=`, the compiler calls `C::operator=` for the base subobject and then assigns each of `D`'s own data members.

```cpp
#include <iostream>

class Z {
public:
    Z()                       { std::cout << "Z0 "; }
    Z(const Z& x)             { std::cout << "Zc "; }
    Z& operator=(const Z& x)  { std::cout << "Z= "; return *this; }
};

class C {
protected:
    Z w;
public:
    C()                       { std::cout << "C0 "; }
    C(const C& x) : w(x.w)    { std::cout << "Cc "; }
    C& operator=(const C& x)  { w = x.w; std::cout << "C= "; return *this; }
};

class D : public C {
private:
    Z z;
public:
    D()            { std::cout << "D0 "; }
    D(const D& x)  { std::cout << "Dc "; }
    // operator= NOT redefined -> compiler-generated version used
};

int main() {
    D d;    std::cout << "UNO\n"; // Output: Z0 C0 Z0 D0 UNO
    D e;    std::cout << "DUE\n"; // Output: Z0 C0 Z0 D0 DUE
    e = d;  std::cout << "TRE";   // Output: Z= C= Z= TRE
}
```

Trace of `e = d;`:
1. Calls `C::operator=(d)` → `w = x.w;` (`Z= `), then prints `C= `.
2. Assigns `D`'s own field: `e.z = d.z;` (`Z= `).

### Case B: Badly Redefined `operator=` (Classic Bug)
```cpp
class Z {
public:
    int x;
    Z() : x(0)                { std::cout << "Z0 "; }
    Z(const Z& other)         { std::cout << "Zc "; }
    Z& operator=(const Z&)    { std::cout << "Z= "; return *this; }
    // Note: in real code, also copy `this->x = other.x;`!
};

class C {
public:
    Z w;
    C()                       { std::cout << "C0 "; }
    C(const C& other) : w(other.w) { std::cout << "Cc "; }
    C& operator=(const C& other) { w = other.w; std::cout << "C= "; return *this; }
};

class D : public C {
public:
    Z z;
    D()            { std::cout << "D0 "; }
    D(const D& x)  { std::cout << "Dc "; }
    D& operator=(const D& x) {
        z = x.z;        // BUG: forgets C's subobject!
        std::cout << "D= ";
        return *this;
    }
};

int main() {
    D d; d.w.x = 3; std::cout << "UNO\n";              // Z0 C0 Z0 D0 UNO
    D e; e.w.x = 5; std::cout << "DUE\n";              // Z0 C0 Z0 D0 DUE
    e = d;          std::cout << "TRE\n";              // Z= D= TRE (no C= !)
    std::cout << e.w.x << " " << d.w.x << " QUATTRO";  // 5 3 QUATTRO
}
```

Two problems here:
1. `C::operator=` is **never called**, so `e.w.x` stays `5` instead of updating to `3`.
2. Trying to manually write `w = x.w;` inside `D::operator=` would not even compile if `w` were `private` in `C`.

### Case C: Properly Redefined `operator=`
Always delegate the base subobject to `B::operator=(x)` explicitly, then assign `D`'s own members, and return `*this`:

```cpp
#include <iostream>

class B {
private:
    int x;
public:
    B(int k = 1) : x(k) {}
    B& operator=(const B& a) {
        x = a.x;
        return *this; // always return *this (omitted in the original slide)
    }
    void print() const { std::cout << "x=" << x; }
};

class D : public B {
private:
    int z;
public:
    D(int k = 2) : B(k), z(k) {}

    D& operator=(const D& x) {
        if (this != &x) {          // self-assignment guard (essential with heap memory)
            this->B::operator=(x); // 1. assign the B subobject
            z = x.z;               // 2. assign D's own fields
        }
        return *this;              // 3. return *this for chaining (a = b = c)
    }

    void print() const { B::print(); std::cout << " z=" << z; }
};

int main() {
    D d1(4), d2(5);
    d1.print(); std::cout << '\n'; // x=4 z=4
    d2.print(); std::cout << '\n'; // x=5 z=5
    d1 = d2;
    d1.print();                    // x=5 z=5
}
```

**Why every line matters:**
* **`B::` qualifier is mandatory:** writing `*this = x;` without `B::` calls `D::operator=` recursively forever (stack overflow).
* **Works with `private` base members:** `B::operator=` handles `B::x` internally, so `D` never needs direct access.
* **Parameter conversion:** passing `x` (`const D&`) works because of the conversion `const D&` → `const B&` (also usable internally inside `D` with `protected`/`private` inheritance).
* **Always `return *this;`:** missing it in a non-`void` `operator=` is undefined behavior and breaks chained assignments like `d1 = d2 = d3;`.

---

## 4. Note on Destruction Order

Destruction runs in the **exact reverse order** of construction:
1. Body of `~D()`
2. `D`'s own data members (in reverse declaration order)
3. Base class destructor `~B()`

---

## Quick Summary

| Operation | Trigger | Compiler-Generated Version | If Redefined Without Calling Base | Correct Custom Pattern |
| :--- | :--- | :--- | :--- | :--- |
| **Default Constructor** | `D d;` | Calls `B()`, then default-constructs `D`'s members *(only if no ctor is declared in `D`)* | Calls `B()` implicitly first | `D() : B(...), member(...) {}` |
| **Parameterized Constructor** | `D d(args);` | *(Not generated)* | Calls `B()` implicitly first | `D(args) : B(...), member(...) {}` |
| **Copy Constructor** | `D e = d;` *(new object)* | Calls `B(x)`, then copies `D`'s members | Calls **default** `B()` and default-constructs `D`'s members | `D(const D& x) : B(x), z(x.z) {}` |
| **Copy Assignment (`operator=`)** | `e = d;` *(existing objects)* | Calls `B::operator=(x)`, then assigns `D`'s members | Does **nothing** for `B` (keeps stale base data) | `if (this != &x) { B::operator=(x); z = x.z; } return *this;` |