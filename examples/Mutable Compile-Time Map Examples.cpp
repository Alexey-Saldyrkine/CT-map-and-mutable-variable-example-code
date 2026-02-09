#include <meta>
using namespace std::meta;
using namespace std;

template <meta::info storage, meta::info unique_key = ^^void>
struct CT_map {
    template <meta::info v>
    struct info_as_type {
        static constexpr meta::info value = v;
    };
    template <meta::info key, meta::info value>
    static consteval void insert() {
        meta::info refl =
            substitute(storage, {reflect_constant(pair<meta::info, meta::info>{unique_key, key})});
        define_aggregate(refl, {data_member_spec(^^info_as_type<value>, {
                                                                            .name = "value"})});
    }
    template <meta::info key>
    static consteval meta::info at() {
        constexpr meta::info refl =
            substitute(storage, {reflect_constant(pair<meta::info, meta::info>{unique_key, key})});
        return decltype([:refl:] ::value)::value;
    }
    static consteval bool contains(meta::info key) {
        meta::info refl =
            substitute(storage, {reflect_constant(pair<meta::info, meta::info>{unique_key, key})});
        return is_complete_type(refl);
    }
};

template <meta::info storage, meta::info unique_key = ^^void, int Hint = 100>
struct CMV {
    using map = CT_map<storage, unique_key>;

    static consteval int latest() {
        int l = 0, r = Hint;
        while (map::contains(reflect_constant(r))) r *= r;
        while (l < r) {
            int mid = (l + r) / 2;
            if (map::contains(reflect_constant(mid))) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        return l - 1;
    }
    template <meta::info value, int index = latest() + 1>
    static consteval void set() {
        map::template insert<reflect_constant(index), value>();
    }
    template <int index = latest()>
    static consteval meta::info get() {
        return map::template at<reflect_constant(index)>();
    }
};

template <meta::info storage, meta::info unique_key = ^^void, int Hint = 100>
struct MCT_map {
    template <meta::info key>
    using CMV_T =
        CMV<storage, reflect_constant(std::pair<meta::info, meta::info>{unique_key, key}), Hint>;

    template <meta::info key, meta::info value, int index = CMV_T<key>::latest()>
    static consteval void insert() {
        CMV_T<key>::template set<value>();
    }

    template <meta::info key, int index = CMV_T<key>::latest()>
    static consteval meta::info at() {
        return CMV_T<key>::template get<>();
    }
};

namespace example {
template <typename T>
consteval meta::info refl(T a) {
    return reflect_constant(a);
}

template <auto>
struct storage;

using map_1 = MCT_map<^^storage, ^^int>;
using map_2 = MCT_map<^^storage, ^^char>;

consteval {
    map_1::insert<refl(1), refl(2)>();     // set initial value for map_1[1]
    map_2::insert<refl(1), refl(2.34)>();  // set initial value for map_2[1]
}
static_assert(map_1::at<refl(1)>() == refl(2));
static_assert(map_2::at<refl(1)>() == refl(2.34));

consteval {
    map_1::insert<refl(1), ^^long long>();  // set new value for map_1[1]
    map_2::insert<refl(1), ^^long>();       // set new value for map_1[1]

    map_1::insert<refl(2), refl(123)>();  // set initial value for map_1[2]
    map_2::insert<refl(2), refl(321)>();  // set initial value for map_2[2]
}
static_assert(map_1::at<refl(1)>() == ^^long long);
static_assert(map_2::at<refl(1)>() == ^^long);

static_assert(map_1::at<refl(2)>() == refl(123));
static_assert(map_2::at<refl(2)>() == refl(321));
};  // namespace example

int main() { return 0; }