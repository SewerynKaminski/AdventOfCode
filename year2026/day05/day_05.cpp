#include "day"
#include <functional>
#include <sstream>
#include <vector>
//---------------------------------------------------------------------------//
namespace aoc::YEAR::DAY {

//---------------------------------------------------------------------------//
// Test data
std::string testinput (
R"([9] [*9] [/2] [1->9] [oct] [bksp])");

//---------------------------------------------------------------------------//
inline std::istream& test_input() {
    static std::stringstream ss;
    return ss = std::stringstream ( testinput );
}

int calc1 ( std::string a, int v ) {
   if ( a[1] == 'b' ) { // [bksp]
      v /= 10;
   } else if ( a[1] == 'o' ) { // [oct]
      std::string s = std::format ( "{:o}", v );
      v = stoi ( s );      
   } else if ( a[1] == '*' ) { // [1]
      v *= a[2]-'0';
   } else if ( a[1] == '/' ) { // [/9]
      v /= a[2]-'0';
   } else if ( a[2] == '-' ) { // [1->9]
      std::string s = std::format ( "{}", v );
      std::ranges::replace ( s, a[1], a[4] );
      v = stoi ( s );
   } else { // [1]
      v *= 10;
      v += a[1] - '0';
   }
   return v;
}

int calc3 ( std::string a, std::string b, std::string c ) {
   int v = 0;
   v = calc1 ( a, v );
   v = calc1 ( b, v );
   v = calc1 ( c, v );
   return v;
}

//---------------------------------------------------------------------------//
void Task_1 ( std::istream& puzzle_input ) {
    auto ans = 0ull;
    std::string line;
    std::vector<std::string> lines;

    //aoc::test_enable();

    auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;

    while ( std::getline ( file, line, ' ' ) ) {
        lines.push_back ( line );
    }
    const int CNT = lines.size();
    std::unordered_set<int> t;
    for ( auto i=0; i<CNT*CNT*CNT; i++) {
       auto ii = i;
       auto i1 = ii % CNT; ii/=CNT;
       auto i2 = ii % CNT; ii/=CNT;
       auto i3 = ii % CNT; ii/=CNT;
       auto v = calc3 ( lines[i3], lines[i2], lines[i1] );
       t.insert ( v );
    }
    ans = std::ranges::fold_left ( t, 0, std::plus() );

    OUT ( ans );
}

std::unordered_set<int> mem;

void calcEx ( const std::vector<std::string>& t, int v = 0 ) {
   if ( v > 9999 ) return;
   if ( mem.contains ( v ) ) return;

   mem.insert ( v );

   for ( auto i = 0; i < t.size(); i++ ) {
      auto vv = calc1 ( t[i], v );
      calcEx ( t, vv );
   }
}

//---------------------------------------------------------------------------//
void Task_2 ( std::istream& puzzle_input ) {
    auto ans = 0ull;
    std::string line;
    std::vector<std::string> lines;

    //aoc::test_enable();

    auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;

    while ( std::getline ( file, line, ' ' ) ) {
        lines.push_back ( line );
    }

    calcEx ( lines );
    ans = std::ranges::fold_left ( mem, 0, std::plus() );

    OUT ( ans );
}

//---------------------------------------------------------------------------//

}
//---------------------------------------------------------------------------//
