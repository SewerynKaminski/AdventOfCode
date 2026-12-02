#include "day"

//---------------------------------------------------------------------------//
namespace aoc::YEAR::DAY {

//---------------------------------------------------------------------------//
// Test data
std::string testinput =
R"()";

//---------------------------------------------------------------------------//
inline std::istream& test_input() {
    static std::stringstream ss;
    return ss = std::stringstream ( testinput );;
}

//---------------------------------------------------------------------------//
int char2int ( char c ) {
   switch ( c ) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
   }
   return -1;
}

//---------------------------------------------------------------------------//
int dist ( char curr, char next ) {
   int c = char2int ( curr );
   int n = char2int ( next );

   auto d = n - c;
   if ( d <= 0 ) d += 6;
   return d;
}

//---------------------------------------------------------------------------//
void Task_1 ( std::istream& puzzle_input ) {
    auto ans = 0ull;
    std::string line;

    //aoc::test_enable();

    std::istream& file = is_test_enabled() ? test_input() : puzzle_input;
    std::getline ( file, line );

    int last = 0;
    for ( auto c : line ) {
       int v = char2int ( c );
       //std::print ( "{} {}\n", c, v );
       auto d = v - last;
       if ( d <= 0 ) d += 6;
       last = v;
       ans += d;
    }

    OUT ( ans );
}

//---------------------------------------------------------------------------//
void Task_2 ( std::istream& puzzle_input ) {
    auto ans = 0ull;
    std::string line;
    
    //aoc::test_enable();

    std::istream& file = aoc::is_test_enabled() ? test_input() : puzzle_input;
    
    std::getline ( file, line );
    
    auto count = [=]( char c ) -> int {
        int l = 0;
        for ( auto v : line ) {
            if ( c == v ) l++;
        }
        return l;
    };

    auto calc = [=,&ans]( char curr, char next )->char {
        if ( auto n = count ( next ); n ) {
            auto d = dist ( curr, next );
            //std::print("{}->{} d:{} n:{}\n", curr, next, d, n);
            ans += d + 6*(n-1);
            return next;
        }
        return curr;
    };

    
    auto curr = 'r';

    curr = calc ( curr, 'r' );
    curr = calc ( curr, 'v' );
    curr = calc ( curr, 'b' );
    curr = calc ( curr, 'g' );
    curr = calc ( curr, 'y' );
    curr = calc ( curr, 'o' );


    OUT ( ans );
}

//---------------------------------------------------------------------------//

}
//---------------------------------------------------------------------------//
