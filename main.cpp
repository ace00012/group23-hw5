#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>
using namespace std;

//prototypes
/*
   Input:    A_alive indicates where Aaron is alive
             B_alive indicates whether Bob is alive
             C_alive indicates whether Charlie is alive
             
   Return:   true if at least two are alive
             otherwise return false
*/
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);

// Aaron shoots (strategy 1)
void Aaron_shoots1(bool& B_alive, bool& C_alive);

// Bob shoots
void Bob_shoots(bool& A_alive, bool& C_alive);

// Charlie shoots
void Charlie_shoots(bool& A_alive, bool& B_alive);

// Aaron shoots (strategy 2)
void Aaron_shoots2(bool& B_alive, bool& C_alive);



/*
   This is a test driver for at_least_two_alive()
*/
void test_at_least_two_alive(void);

// add more prototypes for other test drivers below



int main()
{
   // initialize random number generator
   srand(time(0));
}

// implementation of at_least_two_alive()
bool at_least_two_alive(bool a_alive, bool b_alive, bool c_alive) {
  return (a_alive && b_alive || a_alive && c_alive || b_alive && c_alive);
}

// implementation of Aaron_shoots1()
void Aaron_shoots1(bool& B_alive, bool& C_alive) {
   // Charlie is more accurate, target him first
   if(C_alive) {
      if(rand()%3 == 1) {
         C_alive = false;   // Aaron has 1/3 chance of hitting
      }
   } else if(B_alive) {
      // otherwise, target Bob
      if(rand()%3 == 1) {
         B_alive = false;   // Aaron has 1/3 chance of hitting
      }
   }
}

// implementation of Bob_shoots()
void Bob_shoots(bool& A_alive, bool& C_alive) {
   // Charlie is more accurate, target him first
   if(C_alive) {
      if(rand()%2 == 1) {
         C_alive = false;
      }
   }   else if(A_alive) {
      // otherwise, target Aaron
      if(rand()%2 == 1) {
         A_alive = false;
      }
   }
}

// implementation of Charlie_shoots()
void Charlie_shoots(bool& A_alive, bool& B_alive) {
   // Charlie never misses; Bob is more accurate, target him first
   if(B_alive) {
      B_alive = false;
   } else if(A_alive) {
      // otherwise, target Aaron
      A_alive = false;
   }
}

// implementation of Aaron_shoots2()
void Aaron_shoots2(bool& B_alive, bool& C_alive) {
   // Both Bob and Charlie can only be alive on Aaron's first shot,
   // because Charlie always kills someone on his turn.
   // Strategy 2: intentionally miss that first shot.
   if(B_alive && C_alive) {
      return;
   }
   // After the first shot, behave exactly like strategy 1
   if(C_alive) {
      if(rand()%3 == 1) {
         C_alive = false;   // Aaron has 1/3 chance of hitting
      }
   } else if(B_alive) {
      if(rand()%3 == 1) {
         B_alive = false;   // Aaron has 1/3 chance of hitting
      }
   }
}

//implementation of the test driver for at_least_two_alive()
void test_at_least_two_alive(void) {
  cout << "Unit Testing 1: Function - at_least_two_alive()\n";

  cout << "Case 1: Aaron alive, Bob alive, Charlie alive\n";
  assert(true == at_least_two_alive(true, true, true));
  cout << "Case passed...\n";

  cout << "Case 2: Aaron dead, Bob alive, Charlie alive\n";
  assert(true == at_least_two_alive(false, true, true));
  cout << "Case passed...\n";

  cout << "Case 3: Aaron alive, Bob dead, Charlie alive\n";
  assert(true == at_least_two_alive(true, false, true));
  cout << "Case passed...\n";

  cout << "Case 4: Aaron alive, Bob alive, Charlie dead\n";
  assert(true == at_least_two_alive(true, true, false));
  cout << "Case passed...\n";

  cout << "Case 5: Aaron dead, Bob dead, Charlie alive\n";
  assert(false == at_least_two_alive(false, false, true));
  cout << "Case passed...\n";

  cout << "Case 6: Aaron dead, Bob alive, Charlie dead\n";
  assert(false == at_least_two_alive(false, true, false));
  cout << "Case passed...\n";

  cout << "Case 7: Aaron alive, Bob dead, Charlie dead\n";
  assert(false == at_least_two_alive(true, false, false));
  cout << "Case passed...\n";

  cout << "Case 8: Aaron dead, Bob dead, Charlie dead\n";
  assert(false == at_least_two_alive(false, false, false));
  cout << "Case passed...\n";
}