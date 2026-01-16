#include <iostream>

#include "Events.h"

void event1Sub1(int& a) {
   std::cout << "[Event1] Listener 1, 'a' is " << a << std::endl;

   a += 20;
}

void event1Sub2(int& a) {
   std::cout << "[Event1] Listener 2, 'a' is " << a++ << std::endl;
}

bool event2Sub1(int& a, int& b) {
   std::cout << "[Event2] Listener 1, 'a' is " << a << ", 'b' is " << b << std::endl;

   a = 20;
   b += a / 4;

   return true;
}

// ReSharper disable once CppParameterMayBeConstPtrOrRef
bool event2Sub2(int& a, int& b) {
   std::cout << "[Event2] Listener 2, 'a' is " << a << ", 'b' is " << b << std::endl;

   b += 15;

   return true;
}

int main() {
   // Subscribe to Event 1
   example::EVENT_1.subscribe(event1Sub1);
   example::EVENT_1.subscribe(event1Sub2);

   // Subscribe to Event 2
   example::EVENT_2.subscribe(event2Sub1);
   example::EVENT_2.subscribe(event2Sub2);

   int value1 = 0;
   int value2 = 0;
   int value3 = 0;

   // Post the events
   example::EVENT_1.post(value1);
   const bool event2Return = example::EVENT_2.post(value2, value3);

   std::cout << "[Event1] Final value: 'a' is " << value1 << std::endl;
   std::cout << "[Event2] Final values: return is " << (event2Return ? "true" : "false") << ", 'a' is " << value2 << ", 'b' is " << value3 << std::endl;

   return 0;
}
