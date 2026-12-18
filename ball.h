#ifndef BALL_H  // Prevent this header from being included more than once.
#define BALL_H

class Ball {
public:
    // Create a ball using the default member values below.
    Ball() = default;

    // Create a ball with a specific position, velocity, and radius.
    Ball(double x, double y, double vx, double vy, double radius)
        : x(x), y(y), vx(vx), vy(vy), radius(radius) {}

    // Advance the ball's position by dt seconds.
    void update(double dt) {
        x += vx * dt;  // Horizontal displacement = velocity x time.
        y += vy * dt;  // Vertical displacement = velocity x time.
    }

    // Let the drawing code read the ball's properties.
    double get_x() const { return x; }
    double get_y() const { return y; }
    double get_radius() const { return radius; }

private:
    double x = 100.0;     // Centre's horizontal position, in pixels.
    double y = 100.0;     // Centre's vertical position, in pixels.
    double vx = 0.0;      // Horizontal velocity, in pixels per second.
    double vy = 0.0;      // Vertical velocity, in pixels per second.
    double radius = 20.0; // Radius, in pixels.
};

#endif