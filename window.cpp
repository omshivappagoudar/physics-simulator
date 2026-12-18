#include <X11/Xlib.h> // Declares the Xlib types and functions used to create windows and draw.
#include <iostream>  // Gives us std::cerr for printing error messages.
#include "ball.h" // has ball in it
#include <chrono> // Provides clocks and time duration
#include <thread> // pause between frames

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

    bool running = true; // Keep running until the user requests that we close.

    auto previous_time = std::chrono::steady_clock::now(); // Record the current time.

    while (running) { // Repeat to handle events, update movement, and draw.

        // HANDLE EVENTS

        while (XPending(dpy) > 0) { // Only read events if some are already waiting.
            XEvent e{}; // Create storage for the next event.
            XNextEvent(dpy, &e); // Read a waiting event without pausing for a new one.

            if (e.type == ClientMessage && // Check for a message from another client.
                e.xclient.message_type == wmProtocols && // Check its protocol.
                e.xclient.format == 32 && // Check its data format.
                static_cast<Atom>(e.xclient.data.l[0]) == wmDelete) { // Check for a close request.

                running = false; // Request that the main loop stop.
            }
        }

        if (!running) { // If the user requested a close...
            break; // Leave the main loop before updating or drawing.
        }

        // MEASURE ELAPSED TIME

        auto current_time = std::chrono::steady_clock::now(); // Read the clock again.
        std::chrono::duration<double> elapsed = current_time - previous_time; // Time difference, in seconds.
        double dt = elapsed.count(); // Extract the number of seconds as a double.
        previous_time = current_time; // Save this time for the next iteration.

        // UPDATE THE BALL

        ball.update(dt); // Advance the position by velocity multiplied by elapsed seconds.

        // DRAW THE NEW FRAME

        XClearWindow(dpy, w); // Erase the old circle using the window's background color.

        XDrawArc(
            dpy, w, gc, // Connection, destination window, and drawing settings.
            static_cast<int>(ball.get_x() - ball.get_radius()), // Bounding box's left edge.
            static_cast<int>(ball.get_y() - ball.get_radius()), // Bounding box's top edge.
            static_cast<unsigned int>(2 * ball.get_radius()), // Diameter horizontally.
            static_cast<unsigned int>(2 * ball.get_radius()), // Diameter vertically.
            0, // Start angle.
            360 * 64 // Sweep through a complete circle.
        );

        XFlush(dpy); // Send the clear and drawing requests to the display system.

        std::this_thread::sleep_for(std::chrono::milliseconds(16)); // Pause briefly to limit CPU use.
    }
    // CLEAN UP

    XFreeGC(dpy, gc); // Release the drawing settings we created.
    XDestroyWindow(dpy, w); // Destroy our window.
    XCloseDisplay(dpy); // Close our connection to the X server.

    return 0; // End the program successfully.

} // End the main function.