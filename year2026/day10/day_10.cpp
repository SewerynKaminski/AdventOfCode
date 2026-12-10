#include "day"
#include <climits>

//---------------------------------------------------------------------------//
namespace aoc::YEAR::DAY {

//---------------------------------------------------------------------------//
// Test data
std::string testinput (
R"(###################
#@#...#@....#@....#
#.#.#.#.###.#.#####
#...#.#.#.#.#.#...#
#.#####.#.#.#.#.#.#
#....S#...#S#...#S#
###################

#########################
#@..#.#@....#@..#.#@....#
#.###.#.#####.#.#.#####.#
#.....#.#...#.#.#.#.#...#
#####.#.#.###.###.#.#.###
#....S#....S#....S#....S#
#########################

#########################
#@..#...#@....#.#@......#
#.#.#.#.#.#####.#.#.#####
#.#...#.#.#.....#.#.....#
#.#######.#.###.#.#####.#
#...#...#.#...#.#.#...#.#
#.#.#.###.###.#.#.###.#.#
#.#....S#.....#S#...#..S#
#########################)");

//---------------------------------------------------------------------------//
inline std::istream& test_input() {
    static std::stringstream ss;
    return ss = std::stringstream ( testinput );;
}

//---------------------------------------------------------------------------//
auto load( std::istream& file ) {
    ::std::vector<::std::vector<::std::string>> ret;
    ::std::string line;
    ::std::vector<::std::string> a;

    ret.push_back ( a );
    int i = 0;
    while ( ::std::getline( file, line ) ) {
       if ( line.size() ) {
          ret[i].push_back ( line );
       } else {
          ret.push_back ( a );
          i++;
       }
    }

    return ret;
}

int64_t go ( std::vector<std::string>& data ) {
   auto done = false;

   const int H = data.size();
   const int W = data[0].size();

   std::vector<std::vector<int>> tab;
   tab.resize ( H );
   for ( auto& row : tab ) {
     row.resize( W, -1 );
   }
  
   struct Point{ int r,c; };
   std::vector<Point> p;
   // find '@', 'S'
   for ( int r = 0; r < H; r++ ) {
      for ( int c = 0; c < W; c++ ) {
         if ( data[r][c]=='@' ) tab[r][c] = 0;
         if ( data[r][c]=='.' ) tab[r][c] = INT_MAX;
         if ( data[r][c]=='S' ) {
            tab[r][c] = INT_MAX;
            Point s {r,c};
            p.push_back ( s );
         }
      }
   }

   while ( !done ) {
     done = true;
      for ( int r = 1; r < H-1; r++ ) {
         for ( int c = 1; c < W-1; c++ ) {
            if ( tab[r][c] >= 0 ) {
            auto cur = tab[r][c];
            if ( tab[r-1][c  ]-1 > cur ) {tab[r-1][c  ] = cur + 1; done=false;}
            if ( tab[r  ][c+1]-1 > cur ) {tab[r  ][c+1] = cur + 1; done=false;}
            if ( tab[r+1][c  ]-1 > cur ) {tab[r+1][c  ] = cur + 1; done=false;}
            if ( tab[r  ][c-1]-1 > cur ) {tab[r  ][c-1] = cur + 1; done=false;}
            }
         }
      }
   }
  
   int64_t sum = 0;
   for ( auto& q : p ) {
      sum += tab[q.r][q.c];
   }
   return sum;
}

//---------------------------------------------------------------------------//
void Task_1 ( ::std::istream& puzzle_input ) {
   auto ans = 1ull;

   //aoc::test_enable();

   auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;
   auto data = load( file );

   for ( auto& maze : data ) {
      ans *= go ( maze );
   }

   OUT ( ans );
}

//---------------------------------------------------------------------------//
void Task_2 ( ::std::istream& puzzle_input ) {
    auto ans = 0ull;

    //aoc::test_enable();

    auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;
    auto data = load( file );


    OUT ( ans );
}

//---------------------------------------------------------------------------//

}
//---------------------------------------------------------------------------//
