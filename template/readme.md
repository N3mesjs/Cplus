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
