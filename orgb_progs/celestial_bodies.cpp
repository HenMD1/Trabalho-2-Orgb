#include <cmath>
#include <vector>
#include <random>
#include <iostream>

// Compilação
// g++ celestial_bodies.cpp -o celestial_bodies -static

// Simulação
// ./gem5 orgb_configs/simulate.py run-benchmark -c orgb_progs/celestial_bodies

<<<<<<< HEAD
#define NUM_CELESTIALBODIES 15
=======
#define NUM_CELESTIALBODIES 15
>>>>>>> fixa
#define NUM_STEPS 1000

#define MIN_MASS 1e20
#define MAX_MASS 1e24
#define MAX_POS 1e9
#define MAX_VEL 1e3

#define G 6.67430e-11
#define EPS 1e5

struct Point
{
    double x, y;
};

struct CelestialBody
{
    Point pos;
    Point vel;
    Point force;
    Point acc;
    double mass;
};

Point calc_vec_force(const CelestialBody &b1, const CelestialBody &b2)
{
    double x_diff = b2.pos.x - b1.pos.x;
    double y_diff = b2.pos.y - b1.pos.y;
    double distance = std::sqrt(x_diff * x_diff + y_diff * y_diff + EPS * EPS);

    double force = b1.mass * b2.mass * G / (distance * distance);

    return {force * x_diff / distance, force * y_diff / distance};
}

Point calc_acc(double mass, const Point &force)
{
    return {force.x / mass, force.y / mass};
}

int main()
{
    std::mt19937 rng(42);

    std::uniform_real_distribution<double> mass_dist(MIN_MASS, MAX_MASS);
    std::uniform_real_distribution<double> pos_dist(-MAX_POS, MAX_POS);
    std::uniform_real_distribution<double> vel_dist(-MAX_VEL, MAX_VEL);

    std::vector<CelestialBody> cbs(NUM_CELESTIALBODIES);

    for (auto &cb : cbs)
    {
        cb.mass = mass_dist(rng);
        cb.pos = {pos_dist(rng), pos_dist(rng)};
        cb.vel = {vel_dist(rng), vel_dist(rng)};
    }

    for (int _ = 0; _ < NUM_STEPS; _++)
    {
        for (int cb1 = 0; cb1 < cbs.size() - 1; cb1++)
            for (int cb2 = cb1 + 1; cb2 < cbs.size(); cb2++)
            {
                Point force_cb1 = calc_vec_force(cbs[cb1], cbs[cb2]);
                Point force_cb2 = {-force_cb1.x, -force_cb1.y};

                cbs[cb1].force.x += force_cb1.x;
                cbs[cb1].force.y += force_cb1.y;

                cbs[cb2].force.x += force_cb2.x;
                cbs[cb2].force.y += force_cb2.y;
            }

        for (auto &cb : cbs)
        {
            cb.acc = calc_acc(cb.mass, cb.force);

            cb.vel.x += cb.acc.x;
            cb.vel.y += cb.acc.y;

            cb.pos.x += cb.vel.x;
            cb.pos.y += cb.vel.y;

            cb.force = {0.0, 0.0};
        }
    }

    double checksum = 0.0;
    for (const auto &cb : cbs)
        checksum += cb.pos.x * cb.pos.x + cb.pos.y * cb.pos.y;

    std::cout << "Checksum: " << checksum << '\n';

    return 0;
}
