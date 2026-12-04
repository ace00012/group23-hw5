#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>
#include <cmath>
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

void test_Aaron_shoots1(void);
void test_Bob_shoots(void);
void test_Charlie_shoots(void);
void test_Aaron_shoots2(void);



int main()
{
// initialize random number generator
   srand(time(0));

   // run unit tests
   test_at_least_two_alive();
   test_Aaron_shoots1();
   test_Bob_shoots();
   test_Charlie_shoots();
   test_Aaron_shoots2();

	// test strategy 1
	cout << "\nReady to test strategy 1:\n";
	int a_wins = 0;
	int b_wins = 0;
	int c_wins = 0;
	bool a_alive = true;
	bool b_alive = true;
	bool c_alive = true;
	for(int i=0; i<10000; i++) {
		a_alive = true;
		b_alive = true;
		c_alive = true;
		while(at_least_two_alive(a_alive, b_alive, c_alive)) {
			if(a_alive) {
				Aaron_shoots1(b_alive, c_alive);	// Aaron shoots first
			}
			if(b_alive) {
				Bob_shoots(a_alive, c_alive);		// Bob shoots second
			}
			if(c_alive) {
				Charlie_shoots(a_alive, b_alive);	// Charlie shoots third
			}
		}
		// only one left, give a win to the winner
		if(a_alive) a_wins++;
		if(b_alive) b_wins++;
		if(c_alive) c_wins++;
	}
	// calculate win percentages
	double a_win_percent1 = round((a_wins/10000.0) * 10000) / 100;
	double b_win_percent = round((b_wins/10000.0) * 10000) / 100;
	double c_win_percent = round((c_wins/10000.0) * 10000) / 100;
	cout << "Aaron won " << a_wins << "/10000 duels or " << a_win_percent1 << "%\n";
	cout << "Bob won " << b_wins << "/10000 duels or " << b_win_percent << "%\n";
	cout << "Charlie won " << c_wins << "/10000 duels or " << c_win_percent << "%\n";

	// test strategy 2
	cout << "\nReady to test strategy 2:\n";
	a_wins = 0;
	b_wins = 0;
	c_wins = 0;
	for(int i=0; i<10000; i++) {
		a_alive = true;
		b_alive = true;
		c_alive = true;
		while(at_least_two_alive(a_alive, b_alive, c_alive)) {
			if(a_alive) {
				Aaron_shoots2(b_alive, c_alive);	// Aaron shoots first (intentionally miss first shot)
			}
			if(b_alive) {
				Bob_shoots(a_alive, c_alive);		// Bob shoots second
			}
			if(c_alive) {
				Charlie_shoots(a_alive, b_alive);	// Charlie shoots third
			}
		}
		// only one left, give a win to the winner
		if(a_alive) a_wins++;
		if(b_alive) b_wins++;
		if(c_alive) c_wins++;
	}
	// calculate win percentages
	double a_win_percent2 = round((a_wins/10000.0) * 10000) / 100;
	b_win_percent = round((b_wins/10000.0) * 10000) / 100;
	c_win_percent = round((c_wins/10000.0) * 10000) / 100;
	cout << "Aaron won " << a_wins << "/10000 duels or " << a_win_percent2 << "%\n";
	cout << "Bob won " << b_wins << "/10000 duels or " << b_win_percent << "%\n";
	cout << "Charlie won " << c_wins << "/10000 duels or " << c_win_percent << "%\n";

	// evaluate the two strategies
	if(a_win_percent1 > a_win_percent2) {
		cout << "\nStrategy 1 is better than strategy 2.\n";
	} else {
		cout << "\nStrategy 2 is better than strategy 1.\n";
	}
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

//implementation of the test driver for Aaron_shoots1()
void test_Aaron_shoots1(void) {
  cout << "Unit Testing 2: Function - Aaron_shoots1(B_alive, C_alive)\n";

  bool b_alive;
  bool c_alive;

  cout << "Case 1: Bob alive, Charlie alive\nAaron is shooting at Charlie\n";
  b_alive = true;
  c_alive = true;
  Aaron_shoots1(b_alive, c_alive);
  if(c_alive) {
    cout << "Aaron misses.\n";
  } else {
    cout << "Charlie is dead.\n";
  }

  cout << "Case 2: Bob dead, Charlie alive\nAaron is shooting at Charlie\n";
  b_alive = false;
  c_alive = true;
  Aaron_shoots1(b_alive, c_alive);
  if(c_alive) {
    cout << "Aaron misses.\n";
  } else {
    cout << "Charlie is dead.\n";
  }

  cout << "Case 3: Bob alive, Charlie dead\nAaron is shooting at Bob\n";
  b_alive = true;
  c_alive = false;
  Aaron_shoots1(b_alive, c_alive);
  if(b_alive) {
    cout << "Aaron misses.\n";
  } else {
    cout << "Bob is dead.\n";
  }
  
}

//implementation of the test driver for Bob_shoots()
void test_Bob_shoots(void) {
  cout << "Unit Testing 2: Function - Bob_shoots(A_alive, C_alive)\n";

  bool a_alive;
  bool c_alive;

  cout << "Case 1: Aaron alive, Charlie alive\nBob is shooting at Charlie\n";
  a_alive = true;
  c_alive = true;
  Bob_shoots(a_alive, c_alive);
  if(c_alive) {
    cout << "Bob misses.\n";
  } else {
    cout << "Charlie is dead.\n";
  }

  cout << "Case 2: Aaron dead, Charlie alive\nBob is shooting at Charlie\n";
  a_alive = false;
  c_alive = true;
  Bob_shoots(a_alive, c_alive);
  if(c_alive) {
    cout << "Bob misses.\n";
  } else {
    cout << "Charlie is dead.\n";
  }

  cout << "Case 3: Aaron alive, Charlie dead\nBob is shooting at Aaron\n";
  a_alive = true;
  c_alive = false;
  Bob_shoots(a_alive, c_alive);
  if(a_alive) {
    cout << "Bob misses.\n";
  } else {
    cout << "Aaron is dead.\n";
  }
  
}

//implementation of the test driver for Charlie_shoots()
void test_Charlie_shoots(void) {
  cout << "Unit Testing 2: Function - Charlie_shoots(A_alive, B_alive)\n";

  bool a_alive;
  bool b_alive;

  cout << "Case 1: Aaron alive, Bob alive\nCharlie is shooting at Bob\n";
  a_alive = true;
  b_alive = true;
  Charlie_shoots(a_alive, b_alive);
  assert(false == b_alive);
  cout << "Bob is dead.\n";

  cout << "Case 2: Aaron dead, Bob alive\nCharlie is shooting at Bob\n";
  a_alive = false;
  b_alive = true;
  Charlie_shoots(a_alive, b_alive);
  assert(false == b_alive);
  cout << "Bob is dead.\n";

  cout << "Case 3: Aaron alive, Bob dead\nCharlie is shooting at Aaron\n";
  a_alive = true;
  b_alive = false;
  Charlie_shoots(a_alive, b_alive);
  assert(false == a_alive);
  cout << "Aaron is dead.\n";
  
}

//implementation of the test driver for Aaron_shoots1()
void test_Aaron_shoots2(void) {
  cout << "Unit Testing 2: Function - Aaron_shoots1(B_alive, C_alive)\n";

  bool b_alive;
  bool c_alive;

  cout << "Case 1: Bob alive, Charlie alive\nAaron intentionally misses his first shot\n";
  b_alive = true;
  c_alive = true;
  Aaron_shoots2(b_alive, c_alive);
  assert(true == b_alive && c_alive);
  cout << "Bob and Charlie are both still alive.\n";

  cout << "Case 2: Bob dead, Charlie alive\nAaron is shooting at Charlie\n";
  b_alive = false;
  c_alive = true;
  Aaron_shoots2(b_alive, c_alive);
  if(b_alive) {
    cout << "Aaron misses.\n";
  } else {
    cout << "Charlie is dead.\n";
  }

  cout << "Case 3: Bob alive, Charlie dead\nAaron is shooting at Bob\n";
  b_alive = true;
  c_alive = false;
  Aaron_shoots2(b_alive, c_alive);
  if(b_alive) {
    cout << "Aaron misses.\n";
  } else {
    cout << "Bob is dead.\n";
  }
  
}


