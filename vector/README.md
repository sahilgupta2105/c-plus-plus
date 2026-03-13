# Implementation Notes

## Allocator vs `new`

`new` also initializes the object, which is unnecessary. An allocator allows carving out memory without paying this additional cost.

## Destructor for Moved Objects

Moved objects are in an invalid state but are still valid objects. Their destructor should still be called.

## Universal References

A universal reference function for `push_back` is not possible for a template class because, for the parameter to function as a universal reference, the type needs to be parametrized. However, once the class is instantiated, the type is already resolved and hence always acts as an rvalue. Separate overloaded versions are required for lvalue and rvalue.

## `std::move` Is Required for Forwarding Rvalues

Even if a function takes an rvalue parameter, an additional `std::move` is required to correctly forward the parameter as an rvalue. This is because, in the context of the function, the input rvalue parameter acts as an lvalue (hint: we can take the address of the input parameter, which means it acts as an lvalue [ref: Effective C++]).

# Benchmark Data

## Copy vs Move Semantics for Different Sized Objects

| n_iter    | Small (Copy) | Small (Move) | Medium (Copy) | Medium (Move) | Large (Copy) | Large (Move) |
| :-------- | :----------- | :----------- | :------------ | :------------ | :----------- | :----------- |
| 1         | 4            | 3            | 3             | 3             | 5            | 11           |
| 10        | 2            | 5            | 41            | 132           | 59           | 50           |
| 100       | 5            | 5            | 94            | 113           | 130          | 168          |
| 1,000     | 36           | 34           | 211           | 252           | 526          | 696          |
| 10,000    | 422          | 410          | 1,318         | 1,317         | 6,428        | 3,413        |
| 100,000   | 4,028        | 3,871        | 12,250        | 11,439        | 58,973       | 35,159       |
| 1,000,000 | 34,311       | 33,366       | 122,072       | 121,925       | 546,956      | 388,477      |

<img src="image.png" alt="alt text" width="400">

## Growth Factor Performance Comparison

| Growth Factor | Small (μs) | Medium (μs) | Large (μs) |
| :------------ | :--------- | :---------- | :--------- |
| 1.25          | 72,242     | 264,958     | 503,530    |
| 1.5           | 42,845     | 167,564     | 369,419    |
| 2.0           | 31,582     | 107,130     | 258,569    |

<img src="image-1.png" alt="alt text" width="400">
