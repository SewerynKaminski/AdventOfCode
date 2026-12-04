//---------------------------------------------------------------------------//
#include <day>
#include <set>
namespace aoc::YEAR::DAY {

//---------------------------------------------------------------------------//
// Test data
std::string testinput {
R"(rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???)"};


//---------------------------------------------------------------------------//
inline std::istream& test_input() {
    static std::stringstream ss;
    return ss = std::stringstream ( testinput );
}

std::vector<std::string> load( std::istream& file ) {
  std::vector<std::string> ret;
  std::string line;
  while( std::getline ( file, line ) ){
    ret.push_back ( line );
  }
  return ret;
}

int minimum_instructions ( std::string line ) {
  bool ok = true;
  int d=1;

  for ( ; d < line.size(); d++ ) {
     auto l = line;
     ok = true;
     for ( auto i=0; i<l.size()-d; i++ ) {
        auto& a = l[i];
        auto& b = l[i+d];
        if ( a=='?' && b!='?' ) a = b;
        if ( a!='?' && b=='?' ) b = a;
        if ( a!=b ) {
          ok = false;
          break;
        }
     }
     if ( ok ) break;
  }
  
  return d;
}

//---------------------------------------------------------------------------//
void Task_1 ( std::istream& puzzle_input ) {
    auto ans = 0ull;
    std::string line;

    //aoc::test_enable();

    auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;

    auto lines = load ( file );

    for ( auto& line : lines ) {
       ans += minimum_instructions ( line );
    }

    OUT ( ans );
}

//---------------------------------------------------------------------------//
void Task_2 ( std::istream& puzzle_input ) {
    auto ans = 0ull;

    //aoc::test_enable();

    auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;

    auto lines = load ( file );

    std::string single_line;
    for ( auto& line : lines ) {
       single_line.append ( line );
    }
    ans = minimum_instructions ( single_line );

    OUT ( ans );
}

//---------------------------------------------------------------------------//

}
//---------------------------------------------------------------------------//
