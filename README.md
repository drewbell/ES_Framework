# ES_FrameworkCpp

A Particle library containing the ES_FrameworkCpp, a lightweight event handling task manager.


## Getting started with the ES_FrameworkCpp!

To get started, check out the example usage in the [/example/usage](examples/usage) 
folder. To compile the example, follow the instructions at the top of the .ino
file. 

## Basic Usage
```
#include "ES_FrameworkCpp.h"
#include "ExampleService1.h"
#include "ExampleService2.h"

#define TIME_BETWEEN_RUN_RETURNS_MS 1000

ExampleService1 es1(8, "app.es1");
ExampleService1 es2(8, "app.es2");
Service* services[] = {&es1, &es2};
EventChecker* checkers[] = {&es1, &es2};
ServiceScheduler sched(services, 2, checkers, 2, TIME_BETWEEN_RUN_RETURNS_MS);

void setup() {
  sched.init();   // the default tempy.init() is called by sched.init()
}

void loop() {
  sched.run();    // processes events the service queues receive and 
                  // checks for events when all queues are empty 
}
```

## Documentation

### What is the ES_FrameworkCpp?

The ES_FrameworkCpp (the "framework") is a Events and Services event handler that serves
as a lightweight task manager. This implementation is meant to be run on top of 
the Particle DeviceOS, augmenting the Arduino-like Setup() and Loop() structure
of the Particle development environment without having to resort to multi-threading. 

The multitasking is achieved by using the framework to create an event-driven 
application. The application is made up of events (things that need to be handled) 
and services (modules that can respond to those things). Services each have their
own public mailbox (queues), which is used to receive events from itself or from
other services. 

While it is your code's job to know what to do with events, the framework is 
responsible for checking if service queues contain events and passing those 
events to the respective services to be processed. When all queues are empty 
for all services, the framework then spents time calling any event-checker functions
that the services provide. Event-checkers are critical for detecting things 
that happen within code or in the outside world. 

One way Ed Carryer described the framework was by saying that it adhered to the 
Hollywood Principle: "Don't call us, we'll call you". While you will call some 
of the framework functions, you do not directly call the services' run functions
or event-checkers. The framework takes care of this, and the developer must trust 
that by posting an event to a service, the framework will call the necessary 
functions to handle the event.  

### Structure of the Framework

The framwork begins with the ServiceScheduler class, which contains the init()
and run() functions to initialize and run the framework, 
respectively. A program can have an unlimited number of services, each with its own event queue 
(inherited from the Service class) and priority. Communication between services
is accomplished through posting an event from a sender service to a 
receiver service or services. The event queues are FIFO (first in, first out), 
and are serviced from the highest priority to the lowest. Event-checkers are 
routines that are run when all service queues are empty, and event-checkers are 
routines that look for events and post appropriately if an event is found. 
A program can have an unlimited number of event-checkers.

// insert photo of service queues //

Implementation-wise, services are instances of classes that are derived from the 
Service class. This service class nicely packages the event queue, 
external interface (init(), run(), and post() functions), and other features like logging.

The services are passed to the ServiceScheduler through an array of pointers to 
these services, and the order in the array infer priority. Index 0 is the highest
priority. Event checkers are 

###  Operation of the Framework

### Using the Framework

### Key Programming Concepts for using the Framework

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
function unless absolutely necessary. State machines are the best way to write
non-blocking code for the framework. 


### Structure of the Framework

* An event format, in this case a struct containing an event number and one
event parameter integer. Think of an event like an envelope.
* A service template that contains standard interface components:
    * Init(): an initialization function that the framework calls at bootup
    * Post(): a way to send a message to this service
    * Run(): a function the framework will run when it has an event for the service
    * Event Queue: events posted go to the service's queue
* A dispatching loop that calls the run functions for service that have events
in their queue. 

A program using the framework has one or more services

### Origin 

The framework is a simple event-handler that allows for fast, non-blocking, 
event-driven programming in C++. This implementation has its roots in two places: 
the ME218 mechatronics sequence at Stanford University and 
["A very simple Arduino task manager"](http://bleaklow.com/2010/07/20/a_very_simple_arduino_task_manager.html) 
by Alan Burlison. 

At the core, the framework consists of set of services 


## Contributing

To contribute to this library, contact drew@amber.ag.

## Acknowledgements

Special thanks to Ed Carryer of Stanford University for the teaching, guidance, 
and resources in ME218. Some of the text of this document is copied directly 
or paraphrased from his description of the similar ME218 framework as described in 
the UVFrameworkTemplateV02 Generation 2.3 document "The Events and Services Framework".

Thanks also to Alan Burlison, whose blog post was a great help in getting the 
C++ framework off the ground. 

## LICENSE
Copyright 2020 Drew Bell

Licensed under the <insert your choice of license here> license
