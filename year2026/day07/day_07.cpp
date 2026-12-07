#include "day"
#include <cmath>
//---------------------------------------------------------------------------//
namespace aoc::YEAR::DAY {

//---------------------------------------------------------------------------//
// Test data
std::string testinput (
R"(A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B)");

enum LTYPE { INVALID, POS, DELTA, BETWEEN };
struct Location {
    LTYPE type;
    std::string name;
    int x,y;
    std::string L1;
    std::string L2;
};

struct Point{int x,y;};

Point traverse ( std::vector<Location>& data, std::string name ) {
    for ( auto& l : data ) {
       if ( l.name == name ) {
          if ( l.type==POS ) {
             //std::println ("{},{}",l.x,l.y);
             return Point{l.x,l.y};
          }
          if ( l.type==DELTA ) {
             Point p{l.x,l.y};
             auto d = traverse ( data, l.L1 );
             p.x += d.x;
             p.y += d.y;
             //std::println ("{},{}",p.x,p.y);
             return p;
          }
          if ( l.type==BETWEEN ) {
             auto p1 = traverse ( data, l.L1 );
             auto p2 = traverse ( data, l.L2 );
             //std::println ("{},{}",(p1.x + p2.x)/2, (p1.y + p2.y)/2);
             return Point { (p1.x + p2.x)/2, (p1.y + p2.y)/2 };
          }
          break;
       }
    }
    return Point{};
}

//auto load ( std::vector<std::string>& lines ) {
auto load ( std::istream& file ) {
    std::string line;
    std::vector<Location> data;
    while ( std::getline(file, line) ) {
        std::string name;
        std::string l;
        //std::println ( "{}", line );
        std::stringstream s{line};
        std::getline ( s, name, ' ' );
        //std::println ( "{}", loc );
        std::getline ( s, l, ' ' );
        //std::println ( "{}", l );
        std::getline ( s, l, ' ' );
        if ( l=="at" ) {
            int x,y; char c;
            s >> x; s >> c; s >> y;
            //std::println(" {} ({},{})", name, x, y );
            data.push_back(Location { POS, name, x, y });
        } else if ( l=="between" ) {
            std::string tmp, L1,L2;
            s >> L1; s >> tmp; s >> L2;
            //std::println(" {} {},{}", name, L1, L2);
            data.push_back(Location { BETWEEN, name, 0, 0, L1, L2 });
        } else { 
            char c;
            int dx, dy;
            std::string L1;
            std::stringstream ss{l};
            ss >> dx; ss >> c; ss >> dy;
            s >> L1; s >> L1;
            //std::println(" {} d({},{})+{}", name, dx, dy, L1 );
            data.push_back(Location { DELTA, name, dx, dy, L1 });
        }
    }
    return data;
}

//---------------------------------------------------------------------------//
inline std::istream& test_input() {
    static std::stringstream ss;
    return ss = std::stringstream ( testinput );;
}

void Task_1 ( ::std::istream& puzzle_input ) {
    auto ans = std::string{};

    //aoc::test_enable();

    auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;
    auto data = load ( file );
    /*for ( auto& d : data ) {
      std::println("{} {} {} {} {} {}",
          int(d.type), 
          d.name, 
          d.x, d.y,
          d.L1, d.L2 );
    }*/
    auto p = traverse ( data, "SHOVEL" );
    ans = std::format ( "{},{}", p.x, p.y );
    OUT( ans );
}

void show( std::vector<Location>& data ){
  for ( auto& d : data ) {
      if ( d.type==POS ) {
        std::println ( "{}_x={}", d.name, d.x );
        std::println ( "{}_y={}", d.name, d.y );
      }
      if ( d.type==DELTA   ) {
        std::println ( "{}_x={}_x{}{}",d.name,d.L1,d.x<0?"":"+",d.x);
        std::println ( "{}_y={}_y{}{}",d.name,d.L1,d.y<0?"":"+",d.y);
      }
      if ( d.type==BETWEEN ) {
        std::println ( "{}_x=({}_x+{}_x)/2", d.name, d.L1, d.L2 );
        std::println ( "{}_y=({}_y+{}_y)/2", d.name, d.L1, d.L2 );
      }
  }
}

void show ( std::vector<Location>& data, LTYPE type ) {
  for ( auto& d : data ) {
    if ( d.type==type ) {
      if ( d.type==POS     ) std::println ( "{} {},{}", d.name, d.x, d.y );
      if ( d.type==DELTA   ) std::println ( "{} {}+d({},{})",d.name,d.L1,d.x,d.y);
      if ( d.type==BETWEEN ) std::println ( "{} ({}+{})/2", d.name, d.L1, d.L2 );
    }
  }
}

Location empty{};
Location& find_loc( std::vector<Location>& data, std::string name, LTYPE type ) {
  for ( auto& d : data ) {
    if ( d.type == type && d.name==name ) {
      return d;
    }
  }
  return empty;
}


int replaceDelta( std::vector<Location>& data ) {
  int cnt=0;
  for ( auto& d : data ) {
    if ( d.type == DELTA ) {
      auto q = find_loc( data, d.name, POS );
      auto l = find_loc( data, d.L1, POS );
      if ( q.type==INVALID && l.type==POS ) {
        cnt++;
        d.L1 = "";
        d.x += l.x;
        d.y += l.y;
        d.type = POS;
      } else if ( q.type==POS && l.type==INVALID ) {
        cnt++;
        //d.name = d.L1;
        //d.L1 = "";
        //d.x -= q.x;
        //d.y -= q.y;
        //d.type = POS;
        std::swap ( d.name, d.L1 );
        d.x=-d.x;
        d.y=-d.y;
      }
    }
  }
  return cnt;
}

int replaceBetween( std::vector<Location>& data ) {
  int cnt=0;
  for ( auto& d : data ) {
    if ( d.type == BETWEEN ) {
      auto p = find_loc ( data, d.name, POS );
      auto l1 = find_loc( data, d.L1, POS );
      auto l2 = find_loc( data, d.L2, POS );
      if ( p.type==INVALID && l1.type==POS && l2.type==POS ) {
        cnt++;
        d.L1=""; d.L2="";
        d.x = (l1.x-l2.x)/2;
        d.y = (l1.y-l2.y)/2;
        d.type = POS;
      } else if ( p.type==POS && l1.type==POS && l2.type==INVALID ) {
        cnt++;
        d.L1=""; d.L2="";
        d.x += d.x-l1.x;
        d.y += d.y-l1.y;
        d.type = POS;
      } else if ( p.type==POS && l1.type==INVALID && l2.type==POS ) {
        cnt++;
        d.L1=""; d.L2="";
        d.x += d.x-l2.x;
        d.y += d.y-l2.y;
        d.type = POS;
      } 
    }
  }
  return cnt;
}

//---------------------------------------------------------------------------//
void Task_2 ( ::std::istream& puzzle_input ) {
  auto ans = std::string{};

  //aoc::test_enable();

  auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;
  auto data = load( file );

  auto cnt=1;
  while ( cnt ) {
    cnt = replaceDelta( data ) +
          replaceBetween( data );
  }

  //show ( data );
  
  int a=0,b=0,c=0;
  for ( auto& d : data ) {
    a += d.type==POS;
    b += d.type==DELTA;
    c += d.type==BETWEEN;
  }
  std::println( "{} {} {}",a,b,c);

  OUT ( ans );
}

//---------------------------------------------------------------------------//

}
//---------------------------------------------------------------------------//
