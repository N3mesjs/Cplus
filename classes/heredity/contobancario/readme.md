# The `virtual` Keyword in C++

In C++, the `virtual` keyword is used to support **runtime polymorphism**. It tells the compiler to resolve a function call based on the **actual object type** at runtime, rather than the **pointer or reference type** at compile time.

---

## 1. Why Do We Need It?

Without `virtual`, C++ uses **static binding** (early binding): the function called is determined by the type of the pointer/reference.

With `virtual`, C++ uses **dynamic binding** (late binding): it looks up the correct overridden function using a hidden lookup table called the **vtable** (virtual table).

---

## 2. Basic Example

```cpp
#include <iostream>

class Animal {
public:
    // Virtual function enables polymorphism
    virtual void speak() const {
        std::cout << "Animal sound\n";
    }

    // Always declare a virtual destructor in base classes!
    virtual ~Animal() = default;
};

class Dog : public Animal {
public:
    // 'override' is optional but strongly recommended
    void speak() const override {
        std::cout << "Woof!\n";
    }
};

int main() {
    Animal* pet = new Dog();
    pet->speak(); // Outputs: "Woof!" (because speak() is virtual)
    delete pet;
    return 0;
}
```

---

## 3. Pure Virtual Functions (Abstract Classes)

A **pure virtual function** has no implementation in the base class and uses `= 0`. It forces derived classes to implement it and makes the base class **abstract** (cannot be instantiated directly).

```cpp
class Shape {
public:
    virtual double area() const = 0; // Pure virtual function
    virtual ~Shape() = default;
};

class Circle : public Shape {
    double r;
public:
    Circle(double radius) : r(radius) {}
    double area() const override {
        return 3.14159 * r * r;
    }
};
```

---

## 4. Key Takeaways & Best Practices

| Concept | Description |
| :--- | :--- |
| **`override`** | Always use `override` in derived classes to catch signature mismatches at compile time. |
| **Virtual Destructor** | Always give polymorphic base classes a `virtual` destructor to prevent memory leaks when deleting through a base pointer. |
| **`final`** | Use `final` on a virtual function or class to prevent further overriding or inheritance. |
| **Overhead** | Small runtime cost: one extra pointer (`vptr`) per object and one indirect jump via the `vtable`. |

---

Also for the constructor, copy constructor or destroyes we can assign default with the *virtual* keyword so it will generate an adeguate function for the 
specific child class and not one based on the static binding.