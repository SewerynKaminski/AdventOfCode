#include "day"

//---------------------------------------------------------------------------//
namespace aoc::YEAR::DAY {

//---------------------------------------------------------------------------//
// Test data
std::string testinput[] {
    R"(#####
#####
#####
#####
#####)"
};

//---------------------------------------------------------------------------//
inline std::istream& test_input(int i=1) {
    static std::stringstream ss;
    return ss = std::stringstream ( testinput[i-1] );;
}

//---------------------------------------------------------------------------//
bool isSquare ( std::vector<std::string>& lines, int x, int y, int a ) {
    // x - always valid
    // y - always valid
    if ( y+a >= lines.size() ) return false;
    // x+a - always valid

    return lines[y  ][x  ]=='#'
        && lines[y  ][x+a]=='#'
        && lines[y+a][x  ]=='#'
        && lines[y+a][x+a]=='#';
}

//---------------------------------------------------------------------------//
void Task_1 ( std::istream& puzzle_input ) {
    auto ans = 0ull;
    std::string line;
    std::vector<std::string> lines;
    
    //aoc::test_enable();

    auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;

//    std::string item;
//    std::stringstream ss(str);
    while ( std::getline ( file, line ) ) {
        lines.push_back ( line );
    }

    for ( auto y = 0; y < lines.size() - 1; y++ ) {
        for ( auto x = 0; x < lines[0].length(); x++ ) {
            if ( lines[y][x] == '#' ) {
                for ( auto x2 = x + 1; x2 < lines[0].length(); x2++ ) {
                    if ( lines[y][x2] == '#' ) {
                        ans += isSquare ( lines, x, y, x2 - x );
                    }
                }
            }
        }
    }
    
    OUT ( ans );
}

//---------------------------------------------------------------------------//
bool isSquare ( std::vector<std::string>& lines, int x, int y, int a, int b ) {
    // x - always valid
    // y - always valid
    if ( y+a >= lines.size() ) return false;
    // x+a - always valid
    if ( y+a+b >= lines.size() ) return false;
    if ( x+a-b < 0 || x+a-b>= lines[0].size() ) return false;
    if ( x-b   < 0 ) return false;

    return lines [ y     ][ x     ] == '#'
        && lines [ y+b   ][ x+a   ] == '#'
        && lines [ y+a+b ][ x+a-b ] == '#'
        && lines [ y+a   ][ x-b   ] == '#';
}

//---------------------------------------------------------------------------//
void Task_2 ( std::istream& puzzle_input ) {
    auto ans = 0ull;
    std::string line;
    std::vector<std::string> lines;
        
    //aoc::test_enable();

    auto& file = aoc::is_test_enabled() ? test_input(2) : puzzle_input;

    while ( std::getline ( file, line ) ) {
        lines.push_back ( line );
    }

    for ( auto y = 0; y < lines.size() - 1; y++ ) {
        for ( auto x = 0; x < lines[0].length(); x++ ) {
	    if ( lines[y][x] == '#' ) {
	        for ( auto y2 = y; y2 < lines.size(); y2++ ) {
	            for ( auto x2 = x + 1; x2 < lines[0].length(); x2++ ) {
	                if ( lines[y2][x2] == '#' ) {
	                    ans += isSquare ( lines, x, y, x2 - x, y2 - y );
	                }
	            }
	        }
            }
        }
    }

    OUT ( ans );
}

//---------------------------------------------------------------------------//

}
//---------------------------------------------------------------------------//
