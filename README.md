# C++ Game Template

A template for my C++ games with a focus on multi-platform

# Setup

### 1\. Install Git: <img src="https://git-scm.com/images/logos/downloads/Git-Icon-1788C.svg" alt="Git Logo" width="30">

- Install Git [here](https://git-scm.com/install/)
### 2\. Creating the repository:
- [Go to the creation screen](https://github.com/new?template_name=Cpp-Project-Template&template_owner=HollowBuzzard88) (This link will automatically send you to the creation screen with the template already selected)
- Fill out all the necessary settings

### 3. Clone the repository:
- Open the git terminal
- Type: `git clone --recursive https://github.com/[Your user name]/[Your project name]` (You can copy the address from your browser if you want to)

# Usage

## Building:

The project uses [Premake](https://premake.github.io/) as its build-system. To build an executable just execute the `GenerateProjects.bat` file.

## Infrastructure:

Everything is processed by a Layer system. Layers control Rendering and Events.
The renderer moves from the very top of the `Layerstack` to the bottom. Events move from the bottom to the top.

This ensures that layers rendered last and such on top of everything else, process events first. (This way UI can catch an Event so the rest of the game does not try and process it).

When an Event is dispatched the `Dispatcher` expects an event function to return a bool. This bool controls whether to let the Event pass further through the Layerstack.
Returning `false` will make the Event continue onward.

A layer is added to the Layerstack by calling:
```cpp
ExampleLayer* layer = new ExampleLayer();

m_LayerStack.PushLayer(layer);
```

inside the Application constructor.
A layer can also be removed by calling:

```cpp
m_LayerStack.PopLayer(layer);
```

Furthermore, Layers can also be pushed as an 'Overlay'. Overlays work the same as layers but are pushed to the very bottom of the render stack so that it is rendered last.
They are intended to be used as UI or other similar features.


To create a new Layer, create a `.cpp` & `.h/.hpp` file and

```cpp
#include "Template/Core/Layer.h"
```

You can then declare a class:

```cpp
#pragma once
#include "Template/Core/Layer.h"

namespace Template
{
  class ExampleLayer : public Layer
  {
    ...
  };
}
```

A Layer inherits multiple methods that each have a purpose.


```cpp

virtual void ExampleLayer::OnAttach() {} // Called when the layer is pushed to the layerstack
virtual void ExampleLayer::OnDetach() {} // Called when the layer is popped from the layerstack
virtual void ExampleLayer::OnUpdate() {} // Called every frame
virtual void ExampleLayer::OnEvent(Event& event) {} // Called when an Event reaches the layer
```

`OnAttach()` is intended to be treated as an `Init()` function and `OnDetach()` as a sort of `Destructor`

### Event Handling:

To Handle an event, the appropriate `layer` must first create an `EventDispatcher` object.

Using this, methods of the Layer can then be bound to specified Events:

```cpp
void ExampleLayer::OnEvent(Event& e)
{
    EventDispatcher dispatcher(e);
    dispatcher.Dispatch<WindowCloseEvent>(BIND_EVENT_FN(ExampleLayer::OnWindowClose));
    dispatcher.Dispatch<WindowResizeEvent>(BIND_EVENT_FN(ExampleLayer::OnWindowResize));
}
```

An event function should be declared as follows:
```cpp
bool OnWindowClose(WindowCloseEvent& e);
```

### Logging:

To Log a message you just call a macro:

```cpp
// A log message at the Server level
CL_CORE_TRACE("Message: {}", "Inserted String")
// You can also log as the Client
CL_TRACE("Message Client: {}", 6)

```

If you want to insert something in the message, there needs to be some way to convert it to a string.
Either convert it before hand or add a formatter. (You can look more into it [here](https://stackoverflow.com/questions/59909102/stdformat-of-user-defined-types))

# Project Structure:

```text
.
├── Core/
│   ├── Application(.cpp and .h)
│   ├── Layer(.cpp and .h)
│   ├── LayerStack(.cpp and .h)
│   └── Log(.cpp and .h)
├── Events/
│   ├── Event (Basic abstract type)
│   ├── ApplicationEvents (Window close/move/resize)
│   ├── MouseEvents (Mouse buttons/moved/scrolled)
│   └── KeyEvents (Keys pressed/released)
├── Layers/
│   └── This is the itended direcotory for all created Layers
└── Rendering/
    ├── Renderer (Main thing to call)
    ├── GraphicsAPI (The abstract type implemented by all Graphics API's)
    └── Rendering abstractions (Shaders, Textures, Vertex Arrays/Buffers, etc.)
```
