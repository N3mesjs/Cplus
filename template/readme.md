# Templates

Template are a way for c++ programmers to have generics in their code
here is the syntax:
```cpp
template <class T>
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