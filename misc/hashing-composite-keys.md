# Hashing composite keys for unordered_map / unordered_set

**Why this matters:** `std::unordered_map` needs a `Hash` and a `KeyEqual`. The stdlib provides
`std::hash` for scalars, `std::string`, `std::string_view`, pointers, enums — but **NOT** for
`std::array`, `std::pair`, `std::tuple`, or `std::vector`. So any composite key needs you to supply a hash.

## The rule: when may you specialize `std::hash`?
`[namespace.std]`: you may add a specialization of a standard-library template only if it **depends on
at least one program-defined (user-defined) type.**

- `std::hash<std::array<int,26>>` → **forbidden** (all standard types). UB, ill-formed no diagnostic required.
- `std::hash<MyCounts>` → **allowed** (`MyCounts` is your type).

This is *the* reason you see the "functor as 3rd template argument" idiom for std-lib keys.

## Idiom 1 — key is a std-lib composite (array/pair/tuple): pass a hash functor
Can't specialize `std::hash` for it, so hand the map a functor. `array`/`pair`/`tuple` already define
`operator==`, so you do **not** need a custom `KeyEqual`.

```cpp
struct ArrHash {
    std::size_t operator()(const std::array<int, 26>& a) const noexcept {
        std::size_t h = 0;
        for (int x : a) h = h * 31 + x;      // polynomial fold: memorable (Java's 31), good enough
        return h;
    }
};
std::unordered_map<std::array<int, 26>, V, ArrHash> m;
```

**No-magic-constant alternative** — reuse the stdlib's tuned string hash over the key's raw bytes.
Valid only when the type is contiguous with no padding (`array<int,N>` qualifies; an array of a
padded struct does not — padding bytes are indeterminate):
```cpp
return std::hash<std::string_view>{}(
    {reinterpret_cast<const char*>(a.data()), a.size() * sizeof(int)});
```

## Idiom 2 — wrap in your own type, then specialize `std::hash` (preferred when reused)
Now `unordered_map<Counts, V>` "just works" everywhere with no functor threaded through every declaration.
```cpp
struct Counts {
    std::array<int, 26> a{};
    bool operator==(const Counts&) const = default;   // C++20 defaulted equality
};

template <> struct std::hash<Counts> {
    std::size_t operator()(const Counts& c) const noexcept {
        std::size_t h = 0;
        for (int x : c.a) h = h * 31 + x;
        return h;
    }
};

std::unordered_map<Counts, V> m;   // uses std::hash<Counts> + the defaulted ==
```

## Mixing heterogeneous fields (pair/tuple/struct of different types)
A polynomial fold assumes homogeneous ints. For mixed fields you must *combine* per-field hashes.
XOR/add alone collide badly (`{1,0}` vs `{0,1}`), which is why boost's `hash_combine` mixes with the
golden-ratio constant `0x9e3779b97f4a7c15`. Don't reproduce that constant from memory in an interview —
say **"I'd use `boost::hash_combine`, or fold each field into a polynomial / string hash."**

## Quiz
- Why is there no `std::hash<std::pair<int,int>>`, and what are your two options?
- Exactly when are you allowed to specialize `std::hash`?
- Does an `std::array` key need a custom `KeyEqual`? Does your own struct key?
- When is the `reinterpret_cast` byte-view hash unsafe?
