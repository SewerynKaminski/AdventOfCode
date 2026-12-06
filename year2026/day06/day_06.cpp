#include "day"
#include <cmath>
#include <array>
using namespace std::string_literals;
//---------------------------------------------------------------------------//
namespace aoc::YEAR::DAY {

//---------------------------------------------------------------------------//
// Test data
std::string testinput (
R"(7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3)");
// - swiatelka sa polaczone wylacznie pionowo lub poziomo
// - ulozone sa w kwadrat
// - zawsze sa 4 narozniki (maja 2 polaczenia)
// - krawedzie maja tylko 3 polaczenia (ilosc krawedzi jest podzielna przez 4)
// - swiatelka wewnatrz maja 4 polaczenia
// - suma naroznikow, krawedzi i wnetrza daje pole powierzchni
//---------------------------------------------------------------------------//
inline std::istream& test_input() {
    static std::stringstream ss;
    return ss = std::stringstream ( testinput );;
}

//---------------------------------------------------------------------------//
std::unordered_map<int, std::unordered_set<int>> load ( std::istream& file ) {
  std::unordered_map<int,std::unordered_set<int>> ret;
    while ( !file.eof() ) {
        std::string line;
        std::getline ( file, line );
        if( !line.empty() ) {
           std::unordered_set<int> ids;
           int id;
           char c;
           auto s = std::stringstream(line);
           s >> id;
           s >> c;
           while ( !s.eof() ) {
             int i;
             s >> i;
             ids.insert ( i );
             s >> c;
           }
           
           ret[id] = ids;
        }
    }
    return ret;
}

//---------------------------------------------------------------------------//
void Task_1 ( ::std::istream& puzzle_input ) {
    auto ans = 0ul;
    //aoc::test_enable();

    auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;

    auto lights = load ( file );

    for ( auto& [id, ids] : lights ) {
       for ( auto i : ids ) {
          lights[i].insert(id);
       }
    }

    std::vector<int> corners;
    std::vector<int> edges;
    std::vector<int> inner;
    for ( auto& [id,ids] : lights ) {
       if ( ids.size()==2 ) corners.push_back ( id );
       if ( ids.size()==3 ) edges.push_back ( id );
       if ( ids.size()==4 ) inner.push_back ( id );

       //std::println ( "{}: {}", id, ids.size() );
    }
    std::println("corners:{}, edges:{}, inner:{}",
        corners.size(),
        edges.size(),
        inner.size() );

    const int tab_size = std::sqrt(corners.size() + edges.size() + inner.size());
    std::vector<std::vector<int>> tab;
    tab.resize ( tab_size );
    for( auto& it : tab) it.resize ( tab_size );

    auto cid = corners[0];
    lights.erase ( lights.find( cid ) );
    tab[0][0] = cid;
    for( auto& eid : edges ) {
       if ( lights[eid].contains(cid) ) { 
         //std::println ( "Found edge matching corner {} {}", cid, eid );
         if ( tab[0][1]==0 ) tab[0][1] = eid;
         else tab[1][0]=eid;
         lights.erase ( lights.find ( eid ) );
       }
    }
    // matching left & top edge
    for( int i=1; i<tab_size-1; i++ ) {
       for ( auto& eid : edges ) {      
          if ( lights[eid].contains( tab[0][i]) ) { 
            tab[0][i+1] = eid;
            lights.erase ( lights.find ( eid ) );
          }
          if ( lights[eid].contains ( tab[i][0]) ) {
             tab[i+1][0] = eid;
             lights.erase ( lights.find ( eid ) );
          }
       }
    }
    // matching left down & right up corner
    for ( int i=1; i < 4; i++ ) {
        auto cid = corners[i];
        if ( lights[cid].contains ( tab[0][tab_size-2]) ) {
           tab[0][tab_size-1] = cid;
           lights.erase ( lights.find ( cid ) );
        }
        if ( lights[cid].contains ( tab[tab_size-2][0]) ) {
           tab[tab_size-1][0] = cid;
           lights.erase ( lights.find ( cid ) );
        }
    }

    for( int j = 1; j < tab_size-1; j++ ) {
       for ( int i = 1; i < tab_size-1; i++ ) {
          for ( auto& iid : inner ) {
             if ( lights[iid].contains ( tab[j][i-1] )
                  && lights[iid].contains ( tab[j-1][i] ) ) {
                tab[j][i] = iid;
                lights.erase ( lights.find ( iid ) );
             }
          }
       }
       for ( int eid : edges ) {
          if ( lights[eid].contains ( tab[j][tab_size-2] )
             && lights[eid].contains ( tab[j-1][tab_size-1] ) ) {
             tab[j][tab_size-1] = eid;
             lights.erase ( lights.find ( eid ) );
          }
       }
    }
    for ( int i=1; i < tab_size-1; i++ )
    for ( int eid : edges ) {
       if ( lights[eid].contains ( tab[tab_size-1][i-1] )
          && lights[eid].contains ( tab[tab_size-2][i] ) ) {
          tab[tab_size-1][i] = eid;
          lights.erase ( lights.find ( eid ) );
       }
    }
    for ( auto& it : lights )
       if ( it.second.size() )
          tab[tab_size-1][tab_size-1] = it.first;

    //for ( auto& row : tab )
    //  std::println("{}", row );

    ans = tab[tab_size/2][tab_size/2];

    OUT ( ans );
}

struct Point {
   int x,y;
};

bool operator==(const Point& a, const Point& b){
  return a.x==b.x && a.y==b.y;
}

struct M{
  int a,b,d,e;
};

std::array<M,8> matrix {
/*Brak zmian (jednostkowa)*/  M{ 1,	 0,	 0,	 1},
/*Obrót o 180'*/			        M{-1,	 0,	 0,	-1},
/*Obrót o 90' w lewo*/		    M{ 0,	-1,	 1,	 0},
/*Obrót o 90' w prawo*/		    M{ 0,	 1,	-1,	 0},
/*Odbicie względem osi OX*/		M{ 1,	 0,	 0,	-1},
/*Odbicie względem osi OY*/		M{-1,	 0,	 0,	 1},
/*Odbicie względem y = x*/		M{ 0,	 1,	 1,	 0},
/*Odbicie względem y = -x*/		M{ 0,	-1,	-1,	 0}};

//---------------------------------------------------------------------------//
void Task_2 ( ::std::istream& puzzle_input ) {
    auto ans = ""s;
    //aoc::test_enable();

    auto& file = aoc::is_test_enabled() ? test_input() : puzzle_input;
    
    auto lights = load ( file );

    for ( auto& [id, ids] : lights ) {
       for ( auto i : ids ) {
          lights[i].insert(id);
       }
    }

    std::vector<int> corners;
    std::vector<int> edges;
    std::vector<int> inner;
    for ( auto& [id,ids] : lights ) {
       if ( ids.size()==2 ) corners.push_back ( id );
       if ( ids.size()==3 ) edges.push_back ( id );
       if ( ids.size()==4 ) inner.push_back ( id );
    }

    const int tab_size = std::sqrt(corners.size() + edges.size() + inner.size());
    std::vector<std::vector<int>> tab;
    tab.resize ( tab_size );
    for( auto& it : tab) it.resize ( tab_size );

    auto cid = corners[0];
    lights.erase ( lights.find( cid ) );
    tab[0][0] = cid;
    for( auto& eid : edges ) {
       if ( lights[eid].contains(cid) ) { 
         //std::println ( "Found edge matching corner {} {}", cid, eid );
         if ( tab[0][1]==0 ) tab[0][1] = eid;
         else tab[1][0]=eid;
         lights.erase ( lights.find ( eid ) );
       }
    }
    // matching left & top edge
    for( int i=1; i<tab_size-1; i++ ) {
       for ( auto& eid : edges ) {      
          if ( lights[eid].contains( tab[0][i]) ) { 
            tab[0][i+1] = eid;
            lights.erase ( lights.find ( eid ) );
          }
          if ( lights[eid].contains ( tab[i][0]) ) {
             tab[i+1][0] = eid;
             lights.erase ( lights.find ( eid ) );
          }
       }
    }
    // matching left down & right up corner
    for ( int i=1; i < 4; i++ ) {
        auto cid = corners[i];
        if ( lights[cid].contains ( tab[0][tab_size-2]) ) {
           tab[0][tab_size-1] = cid;
           lights.erase ( lights.find ( cid ) );
        }
        if ( lights[cid].contains ( tab[tab_size-2][0]) ) {
           tab[tab_size-1][0] = cid;
           lights.erase ( lights.find ( cid ) );
        }
    }

    for( int j = 1; j < tab_size-1; j++ ) {
       for ( int i = 1; i < tab_size-1; i++ ) {
          for ( auto& iid : inner ) {
             if ( lights[iid].contains ( tab[j][i-1] )
                  && lights[iid].contains ( tab[j-1][i] ) ) {
                tab[j][i] = iid;
                lights.erase ( lights.find ( iid ) );
             }
          }
       }
       for ( int eid : edges ) {
          if ( lights[eid].contains ( tab[j][tab_size-2] )
             && lights[eid].contains ( tab[j-1][tab_size-1] ) ) {
             tab[j][tab_size-1] = eid;
             lights.erase ( lights.find ( eid ) );
          }
       }
    }
    for ( int i=1; i < tab_size-1; i++ )
    for ( int eid : edges ) {
       if ( lights[eid].contains ( tab[tab_size-1][i-1] )
          && lights[eid].contains ( tab[tab_size-2][i] ) ) {
          tab[tab_size-1][i] = eid;
          lights.erase ( lights.find ( eid ) );
       }
    }
    for ( auto& it : lights )
       if ( it.second.size() )
          tab[tab_size-1][tab_size-1] = it.first;

    auto get_pos = [&tab](int v){
      for ( auto j=0; j< tab.size(); j++ ) {
         for ( auto i=0; i < tab.size(); i++ ) {
            if ( v == tab[j][i] ) return Point{i,j};
         }
      }
      return Point{-1,-1};
    };

    auto p1 = get_pos(1);
    auto p2 = get_pos(2);
    auto p3 = get_pos(3);
    auto pp = get_pos(2026);

    auto ofs1 = p1;
    p1.x -= ofs1.x;
    p1.y -= ofs1.y;
    p2.x -= ofs1.x; 
    p2.y -= ofs1.y;
    p3.x -= ofs1.x;
    p3.y -= ofs1.y;
    
    Point pp1{47,30};//{11,20};
    Point pp2{29,59};//{10,22};
    Point pp3{56,35};//{12,20};

    auto ofs2 = pp1;
    auto c = pp1.x;
    auto f = pp1.y;
    pp1.x -= ofs2.x;
    pp1.y -= ofs2.y;
    pp2.x -= ofs2.x;
    pp2.y -= ofs2.y;
    pp3.x -= ofs2.x;
    pp3.y -= ofs2.y;

    for ( int i=0; i < matrix.size(); i++ ) {
       auto& m = matrix[i];
       Point p{ m.a * p2.x + m.b * p2.y,
                m.d * p2.x + m.e * p2.y };
       if ( pp2==p ) {
          Point p{ m.a * (pp.x-ofs1.x) + m.b * (pp.y-ofs1.y) + c,
                m.d * (pp.x-ofs1.x) + m.e * (pp.y-ofs1.y) + f };
          ans = std::format ( "{},{}", p.x, p.y );
       }
    }

    OUT ( ans );
}
//---------------------------------------------------------------------------//

}
//---------------------------------------------------------------------------//
