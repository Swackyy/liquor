#pragma once

#include "liquor/Liquor.h"

namespace example {
   inline auto EVENT_1 = liquor::Event<void, int&>([](const auto& listeners, int& a) {
      for (auto& listener : listeners) {
         listener(a);
      }
   });

   inline auto EVENT_2 = liquor::Event<bool, int&, int&>([](const auto& listeners, int& a, int& b) {
      for (auto& listener : listeners) {
         listener(a, b);
      }

      return a == b;
   });
}