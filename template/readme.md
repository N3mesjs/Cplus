# Templates

Template are a way for c++ programmers to have generics in their code
here is the syntax:
```cpp
template <class T> //or typename T
T min(T a, T b) {
    return a<b ? a : b;
}
```

## Implicit casting
There are some casting that the compiler do for normal varibles
but also for templates such as:

- lvalue to rvalue: from &T to T
- array to pointer: from T[] to T*
- non constant to constant
- rvalue to constant reference: T to const &T

## Explicit intance
When we call the method declared by a template it will assume the return value
for example:
```cpp
    int d, i, j;
    ...
    d = min(i,j)
```
we can explicit the return type with the `<>` after the template name.
It will be useful for static casting also!
```cpp
    int d, i;
    double j;
    ...
    d = min<int>(i,j) //template gets int min(int, int)
```

## No information hiding
With templates we can have multiple instances and this could cause code bload,
also we have to define them inside the header file with no way to hide the code
to the end user!

## Smart instances
The c++ compiler is smart because it manages the memory and only instance the 
template when its strictly needed to use it or we need the byte size.
> so if we have a pointer to that template it will not instance it!

Another great feature its that the compile don't compile all the methods
but only the **needed** ones!

Due to there implications we cannot have the header file and the .cpp implementation file.
The templates have to be defined and implemented all in the **same** `.h` file!

## Friendship!

`friend` declarations allow an external class or function to access the private and protected members of a class template `C<T>`. Because `C` is not a single class but a blueprint that generates different instantiations (`C<int>`, `C<double>`, etc.), there are **3 types of friendship** depending on how you want to bind the friend to the template instantiations.

---

### 1. Friendship with a NON-template class or function
The friend is a regular (non-parametric) entity. It becomes a friend of **all** possible instantiations of the class template `C`.

```cpp
class A { ... int fun(); };
class B { ... };
bool test();

template <class T>
class C {
    friend int A::fun();
    friend class B;
    friend bool test();
};

```

* `B`, `test()`, and `A::fun()` can access the private members of `C<int>`, `C<double>`, `C<string>`, etc.

---

### 2. Bound (one-to-one) friendship

The friend is also a template, but it is tied to the **same type parameter** as class `C`. Each instantiation `C<T>` is a friend *only* of the corresponding instantiation of the `friend` template.

* *Note:* the friend template declarations must already be visible (forward-declared) before the definition of `C`.

```cpp
template <class T> class C;
template <class T> void f_friend(const C<T>&);

template <class T>
class C {
private:
    T t;
public:
    C(const T& x) : t(x) {}
    // Note: <T> after the function name enforces the 1-to-1 binding
    friend void f_friend<T>(const C<T>&);
};

template <class T>
void f_friend(const C<T>& c) {
    cout << c.t << endl; // OK due to friendship
}

```

* `f_friend<int>` is a friend **only** of `C<int>`, not of `C<double>`.
* `f_friend<double>` is a friend **only** of `C<double>`, not of `C<int>`.
* It works the same way with multiple parameters or classes: e.g., in `C<T1, T2>`, declaring `friend class B<T2, T2>;` makes `C<int, double>` a friend only of `B<double, double>`.

---

### 3. Unbound (many-to-many) friendship

The friend is a template declared with a **new template parameter** (e.g., `V` or `Tp`) independent of `T`. This makes **every** instantiation of the friend template a friend of **every** instantiation of `C<T>`.

```cpp
template <class T>
class C {
    template <class V>
    friend void fun(const C<V>&); // No <T>, parameter V is decoupled from T
private:
    T x;
public:
    C(const T& y) : x(y) {}
};

template <class T>
void fun(const C<T>& z) {
    cout << z.x << " ";    // OK (bound friendship: same type)
    C<double> c(3.1);
    cout << c.x << endl;   // OK (UNBOUND friendship: different type!)
}

```

* When `fun(c)` is called in `main` with `c` of type `C<int>`, the compiler deduces `V = int` at **compile-time** and instantiates `fun<int>`.
* Thanks to unbound friendship, `fun<int>` can access both `z.x` (of type `C<int>`) and `c.x` (of type `C<double>`).
* Analogous syntax for classes and member functions:
```cpp
template <class Tp> friend class B;
template <class Tp> friend int A<Tp>::fun();

```



---

### Quick Summary

| Syntax inside `template <class T> class C` | Friendship Type | Relationship |
| --- | --- | --- |
| `friend void f();` / `friend class B;` | Non-template | `f`/`B` is a friend of **all** `C<T>` |
| `friend void f<T>(...);` | Bound | **1-to-1**: only `f<T>` with `C<T>` |
| `template <class V> friend void f(const C<V>&);` | Unbound | **Many-to-many**: any `f<V>` with any `C<T>` |

---

```markdown
# Nested Classes, Dependent Names, and Static Members in C++ Class Templates

This guide covers how to organize internal helper classes inside a class template using **nested classes**, how to disambiguate dependent names with `typename` and `template`, how to handle **forward declarations**, and how **static data members** behave across template instantiations.

---

## 1. Nested Classes in Class Templates

Instead of exposing a helper class like `QueueItem<T>` at global scope, you can nest it inside the `private:` section of `Queue<T>`. This enforces true **information hiding**: external code cannot see or instantiate `QueueItem`.

```cpp
template <class T>
class Queue {
private:
    // Nested class bound to Queue<T>'s parameter T
    class QueueItem {
    public:
        QueueItem(const T& val);
        T info;
        QueueItem* next;
    };

    QueueItem *primo, *ultimo;
    // ...
};

```

### Key Rules

* **Access rights:** A nested class is just like any other member. The enclosing class (`Queue<T>`) has **no special access** to the `private` members of its nested class (`QueueItem`). Either make `QueueItem`'s members `public` (still hidden because the class itself is `private` inside `Queue`) or declare `friend class Queue<T>;` inside `QueueItem`.
* **Implicit type:** Inside `Queue<T>`, `QueueItem` is not a standalone template—it is an **implicit type** that automatically depends on the enclosing template parameter `T`.

---

## 2. Dependent Names: `typename` vs. `template`

When accessing a member inside a template using `::`, `.`, or `->` (e.g., `C<T>::something`), the compiler does not yet know what `T` is. It cannot tell whether `something` is a static variable, a type, or a template. You must disambiguate using two keywords:

### `typename` (for dependent types)

Use `typename` whenever you refer to a **nested type or typedef** that depends on a template parameter `T` (outside the enclosing class scope).

```cpp
template <class T>
void templateFun(typename C<T>::D d) {
    typename C<T>::X x;      // X is a nested class inside C<T>
    typename C<T>::D d2 = d; // D is a nested class inside C<T>
}

```

* **Not needed** when inside `C<T>` itself (just write `D`).
* **Not needed** when the type is concrete and does not depend on `T` (e.g., `Queue<int>::QueueItem`).

### `template` (for dependent templates)

Use `template` immediately before the name of a **nested class template or method template** accessed through a dependent type or object. Without it, the compiler interprets `<` as the "less than" operator rather than template arguments.

```cpp
// Nested class template: needs BOTH typename and template
typename C<T>::template E<int> e;
e.fun1();

// Nested member function template: needs template (not typename)
C<T> c;
c.template fun2<int>();

```

---

## 3. Forward Declarations & `operator<<` for Nested Classes

When combining a nested `QueueItem` with external `operator<<` overloads, strict forward-declaration rules apply:

* **Allowed:** Forward-declaring the outer class template (`Queue`) and its `operator<<`.
* **Forbidden:** Forward-declaring a nested class (`template <class T> class Queue<T>::QueueItem;` is illegal in C++).

```cpp
// Forward declarations
template <class T> class Queue;
template <class T> std::ostream& operator<<(std::ostream& os, const Queue<T>&);

template <class T>
class Queue {
    // Requires the forward declaration above
    friend std::ostream& operator<< <T>(std::ostream& os, const Queue<T>&);

private:
    class QueueItem {
        friend class Queue<T>;
        friend std::ostream& operator<< <T>(std::ostream& os, const Queue<T>&);
        friend std::ostream& operator<< <T>(std::ostream& os, const typename Queue<T>::QueueItem&);

    private:
        T info;
        QueueItem* next;
    };

    QueueItem *primo, *ultimo;

public:
    // ...
};

// External definition of operator<< for Queue<T>
template <class T>
std::ostream& operator<<(std::ostream& os, const Queue<T>& q) {
    // ...
    return os;
}

// External definition of operator<< for Queue<T>::QueueItem
template <class T>
std::ostream& operator<<(std::ostream& os, const typename Queue<T>::QueueItem& qi) {
    os << qi.info;
    return os;
}

```

---

## 4. Static Data Members in Class Templates

A `static` data member inside a class template is **shared across all objects of the same template instantiation** (e.g., all `Queue<int>` instances share one counter), while different instantiations (`Queue<int>` vs. `Queue<double>`) each get their own independent static variable.

```cpp
template <class T>
class Queue {
private:
    static int counter;
    // ...
};

// Must be initialized OUTSIDE the class (never in the constructor!)
template <class T>
int Queue<T>::counter = 0;

```

* **Lazy instantiation:** A static data member is instantiated (and allocates memory) **only if it is actually used**. Simply declaring it does not reserve memory.

---

## Quick Summary

| Keyword / Pattern | Purpose | Example |
| --- | --- | --- |
| `typename` | Tells the compiler a dependent name is a **type** | `typename Queue<T>::QueueItem qi` |
| `template` | Tells the compiler a dependent name is a **template** (`<` is not less-than) | `typename C<T>::template E<int> e;` / `c.template fun2<int>();` |
| `static` init | Defines and initializes a class-wide variable per instantiation `T` | `template <class T> int Queue<T>::counter = 0;` |

```

```