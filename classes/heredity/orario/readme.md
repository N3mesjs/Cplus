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

