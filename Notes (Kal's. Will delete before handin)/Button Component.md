Button Component:

~~- Give it a target UI element (can be text, image, whatever)~~



Basic:

* Has a 2D Collider

  * Collider dimensions determined by box component (as component is a UI Element's "area of effect". How much a text fills, area for a button to render, etc
* If collider is interacted with, spawn event



Advanced: Colour Manager Add On (not component, added to basic UIElement)

* Holds colours and their states:
* DEFAULT, ACTIVE, IDLE, DISABLED
* All UI elements are able to assign their own colours to these states
* To get the current colour to render, UI Element's make a call to the element's colour manager to get the colour of the currently assigned state









Image needs to have it's box dimensions auto scale with the image size



Render::GetWindowSize() = 1024, 1024



Text Component: Wrapping uses 1024 positioning

&#x09;	Box uses 512 positioning



Image size is supposed to be 100 yet registering 200 

&#x09;- could be image size that's offsetting everything









For some reason button bounding box is 375, 375 for a 100, 100 box

https://github.com/Pseudomanifold/Events/blob/master/Demo.cc

