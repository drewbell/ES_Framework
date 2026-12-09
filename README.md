# ES_Framework

A Particle library containing the ES_Framework, a lightweight event handling task manager.

## Getting started with the ES_Framework

### Installing the Framework
The library can be installed to a project through the Particle CLI or the
Particle Workbench in VSCode. 
```bash
# installing via the CLI
$ particle library add ES_Framework     # add the latest version to the project
$ particle library add ES_Framework@0.0.4    # adds version 0.0.4 to the project
```

### Example Usage
To get started, check out the example usage in the [/example/usage](examples/usage) 
folder. To compile the example, follow the instructions at the top of the .ino file. 

## What is the ES_Framework?
### Overview

The ES_Framework (the "framework") is a Events and Services event handler that serves
as a lightweight task manager. This implementation is meant to be run on top of 
the Particle DeviceOS, augmenting the Arduino-like Setup() and Loop() structure
of the Particle development environment without having to resort to multi-threading. 

The multitasking is achieved by using the framework to create an event-driven 
application. The application is made up of events (things that need to be handled) 
and services (modules that can respond to those things). Services each have their
own public mailbox (queues), which is used to receive events from itself or from
other services. 

While it is your code's job to know what to do with events, the framework is 
responsible for checking if service queues contain events and calling those 
services' run functions to process those events. When all queues are empty for 
all services, the framework then spends time calling any event-checker functions
provided by the services. Event-checkers look for changes in variables or the 
outside world, i.e. sensor measurements, and are critical for detecting things 
that happen within code or in the outside world. 

One way Ed Carryer described the framework was by saying that it adheres to the 
Hollywood Principle: "Don't call us, we'll call you". While you will call some 
of the framework functions, you do not directly call the services' run functions
or event-checkers. The framework takes care of this, and the developer must trust 
that by posting an event to a service, the framework will call the necessary 
functions to handle the event.  

### Structure of the Framework

The framework structure begins in the ServiceScheduler class, which contains
init() and run() functions to initialize and run the framework, respectively. 
A program can have an unlimited number of services, each with its own event 
queue and priority. Communication between services is accomplished through 
posting an the standardized event from a sender service to a receiver service 
or services. The event queues are FIFO (first in, first out), 
and are serviced from the highest priority service first. Event-checkers run 
when all service queues are empty and post to the appropriate service if an 
event is found. As with services, program can have an unlimited number of 
event-checkers.

Implementation-wise, services are instances of classes that are derived from the 
Service class. This service class nicely packages the event queue and other 
features, as described in the [Structure of a Service](#-structure-of-a-service) 
section below.

The services are passed to the ServiceScheduler through an array of pointers to 
these services, and the order in the array infer priority. The first service in 
the array, index 0, is the highest priority. Event checkers are organized in 
the same way.

Here is a flowchart showing the logic of how code flows the the framework:

<img src="./readme_files/es_framework_cpp_flowchart.png" alt="ES Framework Cpp Flowchart" 
 width="85%" height="85%" title="ES Framework Cpp Flowchart">

### Structure of a Service 

A service template that contains standard interface components:
* init(): an initialization function that the framework calls at bootup
* post(): a way to send a message to this service
* run(): a function the framework will run when it has an event for the service
* Event Queue: events posted go to the service's queue

A program using the framework has one or more services

### Structure of a Event
An 'event' when discussing the framework refers to an instance of the ES_Event
struct, shown here. Think of an event like an envelope used to cleanly pass
messages from a service to itself, other services, or both. 

The list of events in an application are defined in a single file, myEvents.h.
There is no limit on how many events an application can have.
```cpp
// structure of ES_Event
struct ES_Event {
    uint16_t EventType;
    uint32_t EventParam;
};
```

## Building an Application Using ES_Framework_Cpp 
To get started from a blank project, start with these steps:
1. Add "ES_Framework.h" to your .ino file
2. Add empty service and checker arrays 
3. Instantiate ServiceScheduler by passing the service, event-checker, and 
timeout information. 
4. Add sched.init() to setup()
5. Add sched.run() to loop()

```cpp
/************** example.ino ***********/
#include "ES_Framework.h"

#define RUN_LOOP_BREAK_TIMEOUT_MS 1000
Service* services[] = {};       // add empty service array
EventChecker* checkers[] = {};  // add empty event checker array

// add a scheduler instance. Right now, there are 0 services and 0 event
// checkers. In the 5th parameter, set the amount of time sched.run() loops 
// before returning to the loop() function.
ServiceScheduler sched(services, 0, checkers, 0, RUN_LOOP_BREAK_TIMEOUT_MS);

void setup() {
  sched.init();   
}

void loop() {
  sched.run();    
}
```
Now, assuming we have two example services from classes ExampleService1 and 
ExampleService2, let's build out our .ino file a little more:

```cpp
/************** example.ino ***********/
#include "ES_Framework.h"
#include "ExampleService1.h"    // include the two service headers
#include "ExampleService2.h"

#define RUN_LOOP_BREAK_TIMEOUT_MS 1000

SYSTEM_THREAD(ENABLED);   // Optional: put system on another thread to make
                          // the DeviceOS more transparent to our application
ExampleService1 es1(8, "app.es1");  // make an instance of each service
ExampleService1 es2(8, "app.es2");  // first param is the queue size

Service* services[] = {&es1, &es2};       // add services to array
EventChecker* checkers[] = {&es1, &es2};  // add if they have event-checkers

// Use NUM_SERVICES() and NUM_CHECKER() macros to easily pass array lengths 
ServiceScheduler sched(services, NUM_SERVICES(services), checkers, 
    NUM_CHECKERS(checkers), RUN_LOOP_BREAK_TIMEOUT_MS);

void setup() {
  sched.init();   // es1.init() and es2.init() are called by sched.init()
}

void loop() {
  sched.run();    // after init, all the work is done here 

  /* resist the urge to put code - functions, flags, etc - here outside of 
   * services as that tends to defeat the purpose of queue-based scheduling */
}
```

Lets briefly take a look at the 5th parameter of the ServiceScheduler, 
runtimeLimit_ms. This specifies how long the sched.run() loop should run before 
returning to the .ino file's loop() function. This is helpful in two ways. 
* First, it allows the scheduler to be run without having to use 
SYSTEM_THREAD(ENABLED), which may be beneficial in some scenarios.
* Second, even when the sytem thread is enabled with SYSTEM_THREAD(ENABLED), 
Particle support suggests allowing the loop() function to return periodically to 
ensure all DeviceOS background tasks are run. Therefore, setting the 
runtimeLimit_ms at something relatively high, say 1-5s, allows for 
closing the loop without adding too much overhead to sched.run().

### Building a Service

To make your service, use inheritance to build your module on top of the 
Service class. The service class provides the following methods: 
```cpp
/************** select excerpts from ES_Service.h ***********/
class Service {     
  public:
    virtual bool init(void) {return true; }   // virtual: replace with your init 
    bool post(ES_Event thisEvent);  // used to post to this service
    uint8_t hasEvents(void);        // returns the number of events in the queue
      
  protected: 
    // the run function is pure virtual, meaning the derived class must replace it
    virtual ES_Event run(ES_Event thisEvent) = 0;   
    
    EventQueue queue;     // this event queue. Do not access directly!
}
```

The first step to making a service is to create the header for the service, 
using the Service class as a base class:

```cpp
/************** ExampleService1.h ***********/
class ExampleService1 : public Service {
  public:
    ExampleService1(uint8_t queueSize, const char* logName): Service(queueSize, 
        logName) {}
    
    bool init(void);    // replacing base class method
    // Add other public methods and variables here

  private:
    ES_Event run(ES_Event thisEvent);   // replacing base class method
    // Add other private variables here
};
```

Let's take a quick look at common things to put into init() and run() methods:

```cpp
/************** ExampleService1.cpp ***********/

#include "ExampleService1.h"

bool ExampleService1::init(void){
    bool init_result = false;        

    // do init stuff

    // Especially if the service is a state machine, it can be useful for a 
    // service to post an event, such as ES_INIT, to itself at the end of init() 
    ES_Event thisEvent;
    thisEvent.EventType = ES_INIT;
    result = ExampleService1::post(thisEvent);

    return init_result; 
}

ES_Event ExampleService1::run(ES_Event thisEvent){
    // run should return an event, ES_NO_EVENT if the event was handled, 
    // or some other event if not. 
    ES_Event returnEvent; 
    returnEvent.EventType = ES_NO_EVENT;    // assume no error

    if (thisEvent.EventType == ES_INIT) {
      // do something
    } else if (thisEvent.EventType == ES_BUTTON_PRESS) {
      // respond to the button prese
    }

    return returnEvent;
}
```

Often, run functions contain a state machine to allow for more robust program
design. Here is a simple example of a basic state machine:

```cpp

// assume that the following are defined in ExampleService1.h:
// typedef enum { InitialPseudoState, LightOff, LightOn} ExampleService1State_t
// ExampleService1State_t currentState = InitialPseudoState;

ES_Event ExampleService1::run(ES_Event thisEvent){
    ES_Event returnEvent; 
    returnEvent.EventType = ES_NO_EVENT;    // assume no error

    ExampleService1State_t nextState = currentState;

    switch (currentState) {
        case InitialPseudoState:
            if (thisEvent.EventType == ES_INIT) {
                nextState = LightOff;
            }
            break;
        case LightOff: 
            if (thisEvent.EventType == ES_BUTTON_PRESS) {
                nextState = LightOn;
                // turn a light ON
            }
            break;
        case LightOn:
            if (thisEvent.EventType == ES_BUTTON_PRESS) {
                nextState = LightOff;
                // turn a light OFF
            } else if (thisEvent.EventType == ES_EXTRA_BRIGHT) {
                // you can handle as many events as you'd like in a state,
                // just add more if-statements. If the state machine becomes
                // too long, you can make a separate function to handle each case. 
            }
            break;
    } 
    currentState = nextState;     // make the transition of states
    return returnEvent;
}
```


In the above examples, ES_BUTTON_PRESS and ES_EXTRA_BRIGHT were sent to the 
service, but where are these events defined and where do events like this 
typically come from? 

Events are defined in the myEvents.h file. The first few events are events used
inside the framework or are reserved, so they should not be modified. After the 
first five, however, an unlimited number of user-defined events can be added.

Here is a myEvents.h file from our example:

```cpp
/****************************************************************************/
// Name/define the events of interest
// Universal events occupy the lowest entries, followed by user-defined events
typedef enum {  ES_NO_EVENT = 0,
                ES_ERROR,  /* used to indicate an error from the service */
                ES_INIT,   /* used to transition from initial pseudo-state */
                ES_TIMEOUT, /* signals that the timer has expired */
                ES_SHORT_TIMEOUT, /* signals that a short timer has expired */
                /* User-defined events start here */
                ES_BUTTON_PRESS,
                ES_EXTRA_BRIGHT,
                // add more events here as needed
                } ES_EventTyp_t ;
/****************************************************************************/
```
To the question of how events are posted to a service, there are 3 main sources 
of events: 
1. **The Service Itself**: services can call their own post function, just like how
ES_INIT was posted to ExampleService1 to tell the state machine that the init()
function was successful
2. **Other Services**: one of the main purposes of the framework is easy and 
clear communication between different tasks. Posting events to other services 
is the primary way of sharing information between tasks. 
3. **Event-Checkers**: event-checkers are constantly being called to search for
new events when the queues are empty, so it makes sense that they are a major
source of events. 

### Event-Checking Functions
Event-checkers, at there core, are simple functions that look for changes in state
and convert those into events that can be posted to Services. Not all services
need to have event-checkers, but those than do can gain the functionality by 
inheriting the EventChecker base class

```cpp
/************** ES_EventChecker.h ***********/
class EventChecker {
  public:
    virtual bool check(void) = 0;  /* pure virtual: must be replaced */
};
```
Back when we set up the ServiceScheduler, we added the ExampleService1 instance 
es1 to the array of service eventCheckers. This is how sched.run() knows to run 
this event-checker.

When an event-checker finds an event, it should post the event and return true. 
If no event is found, the event-checker should return false.

Adding an event-checker to ExampleService1 involves the following code:
```cpp
/************** ExampleService1.h ***********/
class ExampleService1 : public Service, public EventChecker {
  public:
    ExampleService1(uint8_t queueSize, const char* logName): Service(queueSize, 
        logName), EventChecker() {}
  // ...other code 
}

/************** ExampleService1.cpp ***********/
// add this method:
bool ExampleService1::check(void) {
    // a sample event-checker:
    static bool lastButtonState = false;
    bool foundEvent = False;

    bool currentButtonState = readButtonPin();    // assume readButtonPin exists
    if (currentButtonState != lastButtonState) {
        foundEvent = True;

        ES_Event newEvent;
        newEvent.EventType = ES_BUTTON_PRESS;
        post(newEvent);   // post to this service

        lastButtonState = currentButtonState;
    }
    return foundEvent;
}
```

While adding a single event-checker to a service is easy, the syntax in the 
current framework for supporting two or more event-checkers is less clean, but
adding them is still fairly straightforward. Here is an example where we extend
the button checking to support two buttons. Note how the ES_Event EventParam
field is used to include which button was pressed in the event. 

The key things to remember are the following:
1. The event checker should always return after the first event is found 
2. The event checker should return TRUE if an event was found, FALSE otherwise.

```cpp
// multiple event-checkers in one service: 
bool ExampleService1::check(void) {
    if (checkButton(0)) {
      return true;
    }
    
    if (checkButton(1)) {
      return true;
    }
}

bool ExampleService1::checkButton(uint8_t button) {
    static bool lastButtonState[2] = {false, false};
    bool foundEvent = False;

    // assume that readButtonPin() exists
    bool currentButtonState = readButtonPin(button);    

    if (currentButtonState != lastButtonState[button]) {
        foundEvent = True;

        ES_Event newEvent;
        newEvent.EventType = ES_BUTTON_PRESS;
        newEvent.EventParam = button;   // param is 4-bytes of payload data
        post(newEvent);   // post to this service

        lastButtonState[button] = currentButtonState;
    }
    return foundEvent;
}
```

### Handling Interdependent Services
The benefit of this framework being in C++ is the ability to use object-oriented
design, especially inheritance, to simplify services and reduce the boilerplate
code necessary to organize a group of services together. 

One challenge of object-oriented programming, and therefore of ES_Framework, 
is managing interdependent classes. 

For example, how do we post an event from an ExampleService1 object to an 
ExampleService2 object? 

The answer is... pointers. The pointers to other class instances are provided
as parameters to a new init function, say initPtrs(), to be run in the setup() loop.
The code below shows how ExampleService1 instance es1 and ExampleService2 instance 
es2 would get access to the each other's post function and other public 
functions.

```cpp
/************** example.ino file ***********/
ExampleService1 es1(8, "app.es1");  // make an instance of each service
ExampleService1 es2(8, "app.es2");  // first param is the queue size

//... some code omitted for brevity...

void setup() {
  sched.init();   

  es1.initPtrs(&es2);   // these two new inits are needed
  es2.initPtrs(&es1);   // in each, pass in a pointer to the other desired object
}
```
Here are the additions necessary in the ExampleService1 module. Similar changes
are needed in the ExampleService2 module. This process can be repeated for as
many services as necessary.
```cpp
/************** ExampleService1.h ***********/
// note: some code omitted for brevity...
class ExampleService1: public Service, public EventChecker {
  public: 
    bool init(void);    // note: this is the init that the framework calls

    // You must call this initPtrs function before the run() loop. Calling them
    // directly in setup() or wrapped into the init() are two good methods.
    bool initPtrs(ExampleService2* esp); 

  private: 
    ExampleService2* es2Ptr; 
}

/************** ExampleService1.cpp ***********/
bool ExampleService1::initPtrs(EXampleService2* esp){
    bool result = false;

    es2Ptr = esp;      // store parameter as private class member
    result = (es2Ptr != nullptr);   

    return result;
}
```
Now we can extend our event-checker for ExampleService1 to post to 
an ExampleService2 instance as well. 
```cpp
/************** ExampleService1.cpp ***********/
bool ExampleService1::check(void) {
    static bool lastButtonState = false;
    bool foundEvent = False;

    bool currentButtonState = readButtonPin();    
    if (currentButtonState != lastButtonState) {
        foundEvent = True;

        ES_Event newEvent;
        newEvent.EventType = ES_BUTTON_PRESS;
        post(newEvent);           // post to this service
        es2Ptr->post(newEvent);   // post to the ExampleService2 instance

        lastButtonState = currentButtonState;
    }
    return foundEvent;
}
```

### Compiling Interdependent Classes
Now that we see how to post events to other services, how do we get these two
interdependent classes to compile, if one depends on the other? 

The answer is Forward Declaration. 

Forward declaration is simply telling the compiler what something will look
like. The code for that thing - whether a class name, function, or argument -
is not required. 

In the example where ExampleService1 and ExampleService2 post to each other, 
the compiler may throw an error that ExampleService2 is not defined when it tries
to compile ExampleService1. To get around that, add a forward declaration to 
the header file like this: 

```cpp
/************** ExampleService1.h ***********/

class ExampleService2;  // forward declare the interdependent class like this

class ExampleService1: public Service, public EventChecker {
  public: 
    bool init(void);    
    bool initPtrs(ExampleService2* esp); 
    //... 

  private: 
    ExampleService2* es2Ptr; 
    //... 
}
```

### State Machines and Hierarchical State Machines
State machines are an incredibly powerful way to program embedded systems, and the Events and Services framework is built to allow easy implementation of event-based state machines. However, not all services need to be state machines. Here is what the different ways to organize code are and how they compare:
#### Modules
These are normal collections of C++ code that are not built using any of the Framework structures or classes.
#### Services
Services are built upon the Service class. They accept events through their post() function and handle them in their run() function, the latter of which generally has a switch case to respond to the events as necessary.
#### State Machine
A State Machine specifically refers to a Service with a single-level finite state machine implemented within the run() function. The difference between a Service and and a State Machine service - usually just referred to as State Machine - is that a set of states is defined, a current state is kept, and within the run() function, a switch case controls what code paths events take depending on what the current state is. To differentiate State Machines with Hierachical State Machines below, single-level state machines, we'll refer to them a Finite State Machines as the acronym FSM.
  * Pros: incredibly powerful tool for implementing basic systems
  * Cons: states can quickly become complicated and implementations lengthy for moderately- to highly-complex systems
#### Hierarchical State Machines (HSM)
These are similar to state machines but with the ability to nest state machines within states. The result is more complicated syntax, but the advantages are being able to factor out common behavior from states and adding code that transition into and out of states. By nesting state machines, HSMs can better handle complexity than FSMs, solving the major weakness of FSMs.

HSMs services are similar to regular FSM services in that with an HSM, there is always a top-level service to which other state machines can post to. It's notable that all lower-level state machines are NOT services, meaning the events are first handled by the top-level of the HSM - the service - and then passed down into the lower levels of the HSM as desired.

With the change, the structure of the run() function within the HSM changes. Most of the run() function how handles the state, event, and whether to transition to another state at this level or to transition at another level. To keep this abstraction clean, the behavior for each state is decomposed into a "during" function, i.e. "duringStateOne()". The other important feature of a during function is to break the events into 3 categories: ES_ENTRY/ES_ENTRY_HISTORY, ES_EXIT, and everything else. The first two groups manage transitioning states, and the last one is for handling all normal non-transition events. The transition events allow for the states to start or stop anything necessary before moving on to another state. These transition behaviors could be starting or stopping any lower-level state machines, initialing or de-initializing peripherals, etc.

Because the responsibilties of the top level of an HSM differ from the lower levels, there are separate classes for implementing each one:
* HSM(): this class is for lower levels of HSMs and has start() and run() functions. The application should define the states and implement the run() function, the start() function, and during() functions for each state, as well as add other helpful things like logging.
* HSM_Service(): this class is for the top level of an HSM, and it is what it appears to be, which is a class that's based on both the Service and the HSM classes. Applications should implement the functionality described in the HSM() section above, except logging doesn't need to be added because it's embedded in the Service aspect of HSM_Service. For the service component of the HSM_Service, the application should implement an init() function.

#### Other Concepts within HSMs
* ES_ENTRY vs ES_ENTRY_HISTORY:
    * ES_ENTRY: goes to the pre-defind entry state
    * ES_ENTRY_HISTORY: returns to the last state the specified SM was in.

    The entry type is used to call runSM, which calls the during function, which
    calls the startSM function for the new state. It is inside startSM where the
    state for the new SM is determined.
* startSM(): for the lower levels using the HSM() class, the startSM() function
  is called by the higher-level state machine within the during() function's
  block if the event is ES_ENTRY or ES_ENTRY_HISTORY. For example, if the top
  level state machine's is transitoin into state is COOKING and there is an HSM
  inside that state, then the COOKING state's during function will call
  StartCookingSM if the event is ES_ENTRY or ES_ENTRY_HISTORY. For the top level
  of HSMs build using the HSM_Service class, the startSM() function is called
  within the service's init() function with the argument event being ES_ENTRY.
* runSM Default returnEvent:
    * Top-Level HSM state machine: default return event is ES_NO_EVENT, assuming no error
    * For lower HSM state machines: the event passed into the runSM function
        - This is small difference is very important, because it allows events
          that are not handled at the lower levels to return up to the higher
          levels for handling. Lower levels get first crack at events.

#### HSM Transition Mechanics
1. Initialization
    * Steps
        1. Start the HSM by calling startSM() for the top-level SM, the arg of ES_ENTRY
        2. The top-level SM passes this to its during() function, which runs the
           ES_ENTRY block of code. This is simply an Entry as described below.
2. External Transitions
    * Entering a state machine level typically starts from the current level runSM()
      function.
    * Steps:
        1.  In currentSM, makeTransition set true and entry is marked as regular
            or with history.
        2. When makeTransition is true, code at the bottom of the runSM() function
           does three things:
            1. recursively calls runSM() with the event ES_EXIT
            2. sets currentState was the previously specified nextState
            3. recursively calls runSM() with the entryEvent, either ES_ENTRY or
               ES_ENTRY_HISTORY
        3. QUESTION: when should makeTransition be set to true?? 
        2. startSM() is called for lower-level SMs that run in this state
            3. repeat startSM() for any concurrent lower-level SMs
    * Focus: Enter - Entering a State
        * Entry into an state machine happens inside the during() function of the
          higher-level state machine in three steps:
            1. the higher-level state machine does what it needs to enter the state
            2. startSM() is called for any lower-level state machines
            3. repeat startSM() calls for any concurrent state machines on the
               lower level
    * Focus: Exit - Exiting a State
        * Exit from a state also happens inside the during() function of the
          current state and occurs in 3 steps:
            1. call runLowerLevelSM(ES_EXIT) for any lower-level state machines
            2. repeat for any concurrent state machines on the lower level
            3. do any local exit activity 
3. Internal Transitions
    * Internal transitions are transitions between two states on the same level
      of the HSM. In this case, entry and exit code does not need to be run
    * By setting makeTransition = false, the state exit and then entry code is
      skipped.
    * When in doubt, transition. The worst that can happen is ENTRY and EXIT
      functionality happens extra times.

### Event Deferral and Recall
Sometimes a service is in a state where it cannot handle certain event right away. 
Instead of ignoring the event or worse, blocking until the event can be handled, 
it may appropriate to defer the event to a later time. 

For example, if mailman brought a letter containing your power bill at midnight 
(strange, but ok), you would probably put the bill on your desk 
(put it into a deferral queue while you were in a 'sleeping' state), then you'd 
return later the next day to process it (recall it from the deferral queue when
you are in a 'working' state, then handle the event). 

The ES_DeferRecall class ([.h](../ES_DeferRecall.h),[.cpp](../ES_DeferRecall.cpp))
provides this advanced functionality. Like the Service and EventChecker classes, 
you can add the DeferralQueue class to your service by adding it as a base class.

## Key Programming Concepts for using the Framework
It can take some time to acclimate to programming within the framework, but 
don't worry, the reward is worth the effort. Before long, you'll be seamlessly 
designing flexible, well-decomposed modules instead of large, monolithic 
programs filled with flags and spaghetti code.

Here are a few things to keep in mind as you start programming within the 
framework:

1. The framework is *single-threaded*, so only one thing can happen at a time, 
not withstanding software timers, interrupts, or Particle DeviceOS code running 
beneath the framework.  
2. The framework is also *non-preemptive* and *run-to-completion*, meaning that 
whatever code is running in a service must complete before other work is done. 
Services are run in order of a priority set by the programmer, but once a service
starts running to handle an event, higher-priority services that subsequently receive
events in their queues must wait for the original service to finish its run
function before they are serviced. 
3. Therefore, code using the framework should be *non-blocking*, meaning that 
it should return when downtime is expected. As a rule of thumb, never use the delay()
function unless absolutely necessary. Instead, use State machines to 
State machines are hands-down the best way to write non-blocking code for the 
framework, especially when paired with a UML state machine where you can draw
and confirm what your code should be doing.

## Origin 

The framework is a simple event-handler that allows for fast, non-blocking, 
event-driven programming in C++. This implementation has its roots in two places: 
the ME218 mechatronics sequence at Stanford University and 
["A very simple Arduino task manager"](http://bleaklow.com/2010/07/20/a_very_simple_arduino_task_manager.html) 
by Alan Burlison. 

## Contributing

To contribute to this library, visit the repository at https://github.com/drewbell/ES_Framework. 

## Acknowledgements

Special thanks to Ed Carryer of Stanford University for the teaching, guidance, 
and resources in ME218. Some of the text of this document is copied directly 
or paraphrased from his description of the similar ME218 framework as described in 
the UVFrameworkTemplateV02 Generation 2.3 document "The Events and Services Framework".

Thanks also to Alan Burlison, whose blog post was a great help in getting the 
C++ framework off the ground.

And a big thanks to Amber Agriculture, Inc. for allowing this work to be published.

## LICENSE
See LICENSE file in the project root.
