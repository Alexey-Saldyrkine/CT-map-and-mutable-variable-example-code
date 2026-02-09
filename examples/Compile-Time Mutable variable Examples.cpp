#include <meta>
using namespace std::meta;
using namespace std;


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
};

template<meta::info storage, meta::info unique_key = ^^void, int Hint = 100>
struct CMV{
    using map = CT_map<storage,unique_key>;

    static consteval int latest(){
        int l=0, r = Hint;
        while(map::contains(reflect_constant(r))) r*=r;
        while(l<r){
            int mid = (l+r)/2;
            if(map::contains(reflect_constant(mid))){
                l=mid+1;
            }else{
                r = mid;
            }
        }
        return l-1;
    }
    template <meta::info value, int index = latest() + 1>
    static consteval void set(){
        map::template insert<reflect_constant(index),value>();
    }
    template<int index = latest()>
    static consteval meta::info get(){
        return map::template at<reflect_constant(index)>();
    }
};

namespace example{
    template<auto>
    struct storage;
    using var = CMV<^^storage>;
    static_assert(var::latest() == -1); // CMV is empty
    consteval{
        var::set<^^int>(); // set var to ^^int
    }
    static_assert(var::latest() == 0);
    static_assert(var::get() == ^^int); // get var's value
    consteval{
        var::set<^^char>();
    }
    static_assert(var::latest() == 1);
    static_assert(var::get() == ^^char); // get var's value
    consteval{
        var::set<^^long>();
    }
    static_assert(var::latest() == 2);
    static_assert(var::get() == ^^long); // get var's value
    static_assert(var::get<0>() == ^^int); // get a previous value of var
};


int main() { return 0; }