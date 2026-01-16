# Liquor
A tiny one header minimal dynamic event subscription and posting system

## Example

This is not an eventbus system, and so each event type must be created.
We then use that event type to both subscribe and post.

```c++
#include <iostream>

// Single header
#include "liquor/Liquor.h"

// Event type declarations look like this, lets highlight the most important parts
//   > The first template argument is the event's return type, which will be returned when posted.
//   > Any subsequent arguments will be provided to each listener of your event
auto EVENT_1 = liquor::Event<void, int&>(
    // The below is the invoker instance. It takes in:
    // A const vector reference of listeners, we can just use 'const auto&' here
    // The rest of your event's arguments, specified above
   
    [](const auto& listeners, int& a) {
        // Here is the invoker, this code will iterate through our listeners and invoke each one
        // You can provide extra logic here other than invoking, of course
        for (auto& listener : listeners) {
            listener(a);
        }
    }
);

// The listener's signature must exactly match with the event's we are targeting
void listenerFunc(int& param) {
    std::cout << "Hello, from our event listener!" << std::endl;
    param++;
}

int main() {
    // We can subscribe to the event like this
    EVENT_1.subscribe(listenerFunc);
    
    // We can then post the event like this
    int value = 0;
    EVENT_1.post(value);
    
    // Will return 1
    return value;
}
```
Navigate to the `example/` directory for some other examples

I made this small "library" in 20 minutes, it works surprisingly well and is quite easy to use

---
## Links

[Report issues here](https://github.com/Swackyy/liquor/issues)

[Join my discord](https://discord.gg/B9669WDmZk)