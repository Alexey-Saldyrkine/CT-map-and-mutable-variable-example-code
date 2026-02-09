#include <meta>
using namespace std::meta;
using namespace std;

namespace example_1{
    template<auto>
    struct storage;
    template<meta::info v>
    struct info_as_type{
        static constexpr meta::info value = v;
    };
    //example 1a
    template<meta::info key, meta::info value>
    consteval void insert(){
        meta::info refl = substitute(^^storage,{reflect_constant(key)});
        define_aggregate(refl,{data_member_spec(^^info_as_type<value>,{.name = "value"})});
    }
    //example 1b
    template<meta::info key>
    consteval meta::info at(){
        constexpr meta::info refl = substitute(^^storage,{reflect_constant(key)});
        return decltype([:refl:]::value)::value;
    }
    //example 1c
}






namespace example_2{
    template<meta::info storage>
struct CT_map{
    template<meta::info v>
    struct info_as_type{
        static constexpr meta::info value = v;
    };
    template<meta::info key, meta::info value>
    static consteval void insert(){
        meta::info refl = substitute(storage,{reflect_constant(key)});
        define_aggregate(refl,{data_member_spec(^^info_as_type<value>,{.name = "value"})});
    }
    template<meta::info key>
    static consteval meta::info at(){
        constexpr meta::info refl = substitute(storage,{reflect_constant(key)});
        return decltype([:refl:]::value)::value;
    }
    static consteval bool contains(meta::info key){
        meta::info refl = substitute(storage,{reflect_constant(key)});
        return is_complete_type(refl);
    }
    //example 2a
};


    template<auto>
    struct storage;
    using map = CT_map<^^storage>;
    static_assert(map::contains(^^int) == false);
    consteval{
        map::insert<^^int,^^char>();
    }
    static_assert(map::at<^^int>() == ^^char);
    static_assert(map::contains(^^int) == true);
    //example 2b

}

namespace example_3{
    using ::example_2::CT_map;

    template<auto>
    struct storage;
    using map1 = CT_map<^^storage>;
    static_assert(map1::contains(^^int) == false);
    consteval{
        map1::insert<^^int,^^char>(); // inserts a pair into map1
    }
    static_assert(map1::contains(^^int) == true);
    using map2 = CT_map<^^storage>;
    static_assert(map2::at<^^int>() == ^^char); // map2 sees the same pair as its own
    //example 3
}

namespace example_4{
    template<meta::info storage, meta::info unique_key = ^^void>
struct CT_map{
    template<meta::info v>
    struct info_as_type{
        static constexpr meta::info value = v;
    };
    template<meta::info key, meta::info value>
    static consteval void insert(){
        meta::info refl = substitute(storage,{reflect_constant(pair<meta::info,meta::info>{unique_key,key})});
        define_aggregate(refl,{data_member_spec(^^info_as_type<value>,{.name = "value"})});
    }
    template<meta::info key>
    static consteval meta::info at(){
        constexpr meta::info refl = substitute(storage,{reflect_constant(pair<meta::info,meta::info>{unique_key,key})});
        return decltype([:refl:]::value)::value;
    }
    static consteval bool contains(meta::info key){
        meta::info refl = substitute(storage,{reflect_constant(pair<meta::info,meta::info>{unique_key,key})});
        return is_complete_type(refl);
    }
    //example 4a
};

    template<auto>
    struct storage;
    using map1 = CT_map<^^storage, reflect_constant(1)>;
    static_assert(map1::contains(^^int) == false);
    consteval{
        map1::insert<^^int,^^char>(); // creates the specialization storage<{^^1,^^int}>
    }
    static_assert(map1::at<^^int>() == ^^char); // searches for the specialization storage<{^^1,^^int}>
    static_assert(map1::contains(^^int) == true);

    using map2 = CT_map<^^storage, reflect_constant(2)>;
    static_assert(map2::contains(^^int) == false); // searches for the specialization storage<{^^2,^^int}>
    consteval{
        map2::insert<^^int,^^long>(); // creates the specialization storage<{^^2,^^int}>
    }
    static_assert(map2::at<^^int>() == ^^long); // searches for the specialization storage<{^^2,^^int}>
    static_assert(map2::contains(^^int) == true);
    //example 4b
}


int main() { return 0; }