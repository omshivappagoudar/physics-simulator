#include <X11/Xlib.h> // Declares the Xlib types and functions used to create windows and draw.
#include <iostream>  // Gives us std::cerr for printing error messages.
#include "ball.cpp" // has ball in it

int main() { // The function where execution of our C++ program begins.


    Ball ball(100.0, 200.0, 50.0, 0.0, 30.0); // Centre (100,200), moving right at 50 pixels/s.

    // CONNECT TO THE DISPLAY SYSTEM

    Display* dpy = XOpenDisplay(nullptr); // Connect to the default X display; dpy stores a pointer to that connection.

    if (dpy == nullptr) { // A null pointer means the connection failed.
        std::cerr << "Could not connect to the display.\n"; // Print an error; \n starts a new line.
        return 1; // End the program with a nonzero exit code, indicating failure.
    } // End the connection-failure check.

    // GET COLORS

    int screen = DefaultScreen(dpy); // Get the default screen number for this display connection.

    unsigned long blackColor = BlackPixel(dpy, screen); // Get the screen's pixel value for black.
    unsigned long whiteColor = WhitePixel(dpy, screen); // Get the screen's pixel value for white.

    // CREATE THE WINDOW

    Window w = XCreateSimpleWindow( // Create a window and store its identifier in w.
        dpy,                       // The display connection to use.
        DefaultRootWindow(dpy),    // The parent window; using the root makes this a top-level application window.
        0, 0,                      // Requested x and y position; the window manager may choose another position.
        800, 600,                  // The window's interior width and height, in pixels.
        0,                         // Width of the X11 border; this is separate from the title bar and frame.
        blackColor,                // Border color; it has no visible effect when the border width is zero.
        whiteColor                 // Background color of the window.
    ); // Finish the function call.

    XStoreName(dpy, w, "Physics Simulator"); // Set the window title.

    // CHOOSE WHICH EVENTS WE WANT TO RECEIVE

    XSelectInput(dpy, w, ExposureMask); // Ask for Expose events, which tell us when content needs redrawing.

    // SET UP THE CLOSE BUTTON

    Atom wmProtocols = XInternAtom(dpy, "WM_PROTOCOLS", False); // Get the identifier for window-manager protocol messages.
    Atom wmDelete = XInternAtom(dpy, "WM_DELETE_WINDOW", False); // Get the identifier for a request to close a window.

    XSetWMProtocols(dpy, w, &wmDelete, 1); // Tell the window manager we handle close requests; & passes the address, and 1 is the number of protocols.

    // PREPARE TO DRAW

    GC gc = XCreateGC(dpy, w, 0, nullptr); // Create a graphics context: drawing settings; 0 and nullptr request default settings.
    XSetForeground(dpy, gc, blackColor); // Change the drawing color in that graphics context to black.

    XMapWindow(dpy, w); // Request that the window be made visible.
    XFlush(dpy); // Send pending requests to the X server now, including the request to show the window.

    // PROCESS EVENTS UNTIL THE USER CLOSES THE WINDOW

    bool running = true; // A Boolean variable that controls whether our event loop continues.

    while (running) { // Repeat this block while running is true.

        XEvent e{}; // Create an event variable; {} initializes its storage to zero.
        XNextEvent(dpy, &e); // Get the next event and write it into e; wait if there are no events.

        if (e.type == Expose) { // Check whether this event asks us to redraw window contents.

            /*
            XDrawLine( // Request that a line be drawn.
                dpy,   // Use this display connection.
                w,     // Draw inside this window.
                gc,    // Use these drawing settings, including our black color.
                100, 100, // Starting point: x = 100, y = 100.
                300, 200  // Ending point: x = 300, y = 200.
            ); // Finish the drawing request.
            */

            /*
            XDrawArc(
                dpy, // This display
                w, // this window
                gc, // Drawing settings
                100, 100, // Upper corner of bounding box
                100,    // Lengtj
                100,    // Width
                0,      // Start angle
                360*64);   // End angle
            */    

            XDrawArc(
                dpy, w, gc,                                      // Connection, window, drawing settings.
                static_cast<int>(ball.get_x() - ball.get_radius()), // Left edge of the circle's bounding box.
                static_cast<int>(ball.get_y() - ball.get_radius()), // Top edge of the bounding box.
                static_cast<unsigned int>(2 * ball.get_radius()), // Bounding box width: diameter.
                static_cast<unsigned int>(2 * ball.get_radius()), // Bounding box height: diameter.
                0,                                              // Start angle.
                360 * 64                                        // Full circle; Xlib uses 1/64-degree units.
            );

            XFlush(dpy); // Send the drawing request to the X server now.

        } // End the repaint-event handling.

        if (e.type == ClientMessage && // First check that this is a message from another client, such as the window manager.
            e.xclient.message_type == wmProtocols && // Check that the message concerns a window-manager protocol.
            e.xclient.format == 32 && // Check that the message data uses the expected 32-bit format.
            static_cast<Atom>(e.xclient.data.l[0]) == wmDelete) { // Interpret the first data item as an Atom and check whether it means "close."

            running = false; // Stop repeating the event loop after this iteration.

        } // End the close-request handling.

    } // End the loop body; test running again before another iteration.

    // CLEAN UP

    XFreeGC(dpy, gc); // Release the drawing settings we created.
    XDestroyWindow(dpy, w); // Destroy our window.
    XCloseDisplay(dpy); // Close our connection to the X server.

    return 0; // End the program successfully.

} // End the main function.