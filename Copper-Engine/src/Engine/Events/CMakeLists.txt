list(APPEND eventsSources Event.h InputEvents.h RegistryEvent.h WindowEvent.h)
list(TRANSFORM eventsSources PREPEND src/Engine/Events/)

list(APPEND sources ${eventsSources})
