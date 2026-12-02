#include "day"
#include <print>
#include <functional>

//---------------------------------------------------------------------------//
namespace aoc::YEAR::DAY {

//---------------------------------------------------------------------------//
// Test data
std::string testinput (
    R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76)" );

inline std::istream& test_input() {
    static std::stringstream ss;
    return ss = std::stringstream ( testinput );;
}

//---------------------------------------------------------------------------//
void Task_1 ( std::istream& puzzle_input ) {
    auto ans = 0ull;
    std::string line;

    //aoc::test_enable();

    auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;

    std::unordered_map<int,int> map;
    while ( getline ( file, line ) ){
      int v = std::stoi(line);
      map[v] += 1;
    }

    using PairRef = std::reference_wrapper<const std::pair<const int, int>>;
    
    
    std::vector<PairRef> sorted ( map.begin(), map.end() );
    std::ranges::sort ( sorted, []( const PairRef& a, const PairRef& b)->bool{ return a.get().second > b.get().second; } );
    
    //for(auto x: sorted)
    //std::print ( "{}", x.get() );
    ans = sorted[0].get().first * sorted[1].get().first * sorted[2].get().first;

    OUT ( ans );
}

//---------------------------------------------------------------------------//
void Task_2 ( std::istream& puzzle_input ) {
    auto ans = 0ull;
    std::string line;

    //aoc::test_enable();

    auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;

    std::unordered_map<int,int> map;
    while ( getline ( file, line ) ){
      int v = std::stoi(line);
      map[v] += 1;
    }

    using PairRef = std::reference_wrapper<const std::pair<const int, int>>;
    
    std::vector<PairRef> sorted ( map.begin(), map.end() );
    std::ranges::sort ( sorted, []( const PairRef& a, const PairRef& b)->bool{ return a.get().second < b.get().second; } );
    
    ans = sorted[0].get().first * sorted[1].get().first * sorted[2].get().first;

    OUT ( ans );
}

//---------------------------------------------------------------------------//
}

//---------------------------------------------------------------------------//
