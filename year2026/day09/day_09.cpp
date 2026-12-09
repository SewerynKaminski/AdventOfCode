#include "day"

//---------------------------------------------------------------------------//
namespace aoc::YEAR::DAY {

//---------------------------------------------------------------------------//
// Test data
::std::string testinput (
R"(...#..
......
F...F.
L..7..
......
...#..)");

//---------------------------------------------------------------------------//
inline ::std::istream& test_input() {
    static std::stringstream ss;
    return ss = std::stringstream ( testinput );;
}

//---------------------------------------------------------------------------//
auto load ( ::std::istream& file ) {
    ::std::string line;
    ::std::stringstream ss;
    int width, height=0;
    ::std::vector<std::string> data;


    while ( ::std::getline (file, line, '\n') ) {
       data.push_back( line );
       height++;
    }
    width = data[0].size();

    return ::std::make_tuple ( data, width, height );
}

//---------------------------------------------------------------------------//
char number2tile( int tile ) {
    if ( tile > 0 ) {
        if ( tile == 3 ) return 'L';
        if ( tile == 5 ) return '|';
        if ( tile == 9 ) return 'J';
        if ( tile == 6 ) return 'F';
        if ( tile == 10 ) return '-';
        if ( tile == 12 ) return '7';
    }
    return '.';
}

uint64_t microseconds ( const char c ) {
  switch ( c ) {
     case '|': return 2;
     case '-': return 3;
     case 'F': return 5;
     case '7': return 7;
     case 'L': return 11;
     case 'J': return 13;
  };
  return 0;
}

uint64_t time_tile ( const ::std::vector<std::string>& data, int r, int c ) {
   return microseconds(data[r][c])*( 1 + uint64_t(r) + uint64_t(c)*1000ull );
}

//---------------------------------------------------------------------------//
void Task_1 ( ::std::istream& puzzle_input ) {
    auto ans = 0ull;

    //aoc::test_enable();

    auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;
    auto [data,width,height] = load ( file );

    bool run = true;
    while ( run ) {
        run = false;
        for ( int r = 0; r<height; r++ ){
            for ( int c = 0; c<width; c++ ) {
                if ( data[r][c]=='.' ) {
                    char tile;
                    int num=0;
                    if ( r>0 && (
                        data[r-1][c]=='|' ||
                        data[r-1][c]=='F' ||
                        data[r-1][c]=='7') ) num|=1;
                    if ( c<width-1 && (
                        data[r][c+1]=='-' ||
                        data[r][c+1]=='7' || 
                        data[r][c+1]=='J') ) num|=2;
                    if ( r<height-1 && (
                        data[r+1][c]=='|' ||
                        data[r+1][c]=='J' ||
                        data[r+1][c]=='L') ) num|=4;
                    if ( c>0 && (
                        data[r][c-1]=='-' ||
                        data[r][c-1]=='F' ||
                        data[r][c-1]=='L' ) ) num|=8;
                    tile = number2tile ( num );
                    if ( tile!='.' ) {
                        data[r][c] = tile;
                        run=true;
                    }

                    if ( r>0        && data[r-1][c  ]=='.' ) num|=1;
                    if ( c<width-1  && data[r  ][c+1]=='.' ) num|=2;
                    if ( r<height-1 && data[r+1][c  ]=='.' ) num|=4;
                    if ( c>0        && data[r  ][c-1]=='.' ) num|=8;
                    tile = number2tile ( num );
                    if ( tile!='.' ) {
                        data[r][c] = tile;
                        run = true;
                    }
                }
            }
        }
    }

    for ( int r = 0;  r < height; r++ ) {
        for( int c = 0; c < width; c++ ) {
            ans += time_tile ( data, r, c );
        }
    }

    OUT ( ans );
}

//---------------------------------------------------------------------------//
void Task_2 ( ::std::istream& puzzle_input ) {
    auto ans = 0ull;

    //aoc::test_enable();

    auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;
    auto [data,width,height] = load ( file );

    OUT ( ans );
}

//---------------------------------------------------------------------------//

}
//---------------------------------------------------------------------------//
