#include <meta>
using namespace std::meta;

namespace example_1 {
template <typename T>
struct A;
constexpr auto refl_1 = ^^A<int>;
constexpr auto refl_2 = substitute(^^A, {
                                            ^^int});
static_assert(refl_1 == refl_2);  // using substitute is the same as manually writing it
// example 1
}  // namespace example_1

namespace example_2 {
struct A;     // incomplete type
struct B {};  // complete type
static_assert(is_complete_type(^^A) == false);
static_assert(is_complete_type(^^B) == true);
// example 2
}  // namespace example_2

namespace example_3 {
template <typename>
struct A;  // incomplete class template
template <>
struct A<int> {};  // complete explicit template specialization
template <>
struct A<long>;  //  incomplete explicit template specialization
static_assert(is_complete_type(^^A<long>) == false);
static_assert(is_complete_type(^^A<char>) == false);
static_assert(is_complete_type(^^A<int>) == true);
// example 3
}  // namespace example_3

namespace example_4a {
struct A;
static_assert(is_complete_type(^^A) == false);
consteval {
    define_aggregate(^^A, {
                          });  // completes the type
}
static_assert(is_complete_type(^^A) == true);
// example 4a
}  // namespace example_4a
namespace example_4b {
struct A;
static_assert(is_complete_type(^^A) == false);
struct A {};  // completes the type
static_assert(is_complete_type(^^A) == true);
// example 4b
}  // namespace example_4b

namespace example_5a {
template <typename>
struct A;
consteval {
    define_aggregate(^^A<int>, {
                               });
}
static_assert(is_complete_type(^^A<int>) == true);
static_assert(is_complete_type(^^A<char>) == false);
// example 5a
}  // namespace example_5a
namespace example_5b {
template <typename>
struct A;
template <>
struct A<int> {};
static_assert(is_complete_type(^^A<int>) == true);
static_assert(is_complete_type(^^A<char>) == false);
// example 5b
}  // namespace example_5b

namespace example_6 {
struct A1;
consteval {
    define_aggregate(^^A1, {
                               data_member_spec(^^int, {
                                                           .name = "value"})});
}
struct A2 {
    int value;
};
// example 6
}  // namespace example_6

namespace example_7a {
template <int N>
struct Helper;
struct TU_Ticket {
    static consteval int latest() {
        int k = 0;
        while (is_complete_type(substitute(^^Helper, {
                                                         std::meta::reflect_constant(k)})))
            ++k;
        return k;
    }

    static consteval void increment() {
        define_aggregate(substitute(^^Helper,
                                    {
                                        std::meta::reflect_constant(latest())}),
                         {});
    }
};
consteval { TU_Ticket::increment(); }
constexpr int a = TU_Ticket::latest();
static_assert(a == 1);
consteval { TU_Ticket::increment(); }
constexpr int b = TU_Ticket::latest();
static_assert(b == 2);
// example 7a
}  // namespace example_7a

namespace example_7b {
template <int N>
struct Helper;
struct TU_Ticket {
    static consteval int latest() {
        int k = 0;
        while (is_complete_type(substitute(^^Helper, {
                                                         std::meta::reflect_constant(k)})))
            ++k;
        return k;
    }

    static consteval void increment() {
        define_aggregate(substitute(^^Helper,
                                    {
                                        std::meta::reflect_constant(latest())}),
                         {});
    }
};

template <>
struct Helper<TU_Ticket::latest()> {};
constexpr int a = TU_Ticket::latest();
static_assert(a == 1);
template <>
struct Helper<TU_Ticket::latest()> {};
constexpr int b = TU_Ticket::latest();
static_assert(b == 2);
// example 7b
}  // namespace example_7b

namespace example_8 {
template <int N>
struct Helper;
struct TU_Ticket {
    static consteval int latest() {
        int k = 0;
        while (is_complete_type(substitute(^^Helper, {
                                                         std::meta::reflect_constant(k)})))
            ++k;
        return k;
    }

    static consteval void increment() {
        define_aggregate(substitute(^^Helper,
                                    {
                                        std::meta::reflect_constant(latest())}),
                         {});
    }
};
consteval {
    TU_Ticket::increment();  // increment once
    TU_Ticket::increment();  // increment twice
}
static_assert(is_complete_type(^^Helper<0>) ==
              true);  // class is complete, 0 is not the current value
static_assert(is_complete_type(^^Helper<1>) ==
              true);  // class is complete, 1 is not the current value
static_assert(is_complete_type(^^Helper<2>) ==
              false);  // class is incomplete! 2 is the current value, no need to search further
static_assert(TU_Ticket::latest() == 2);
// example 8

}  // namespace example_8

int main() { return 0; }