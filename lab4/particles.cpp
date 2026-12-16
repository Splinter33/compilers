#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

struct Particle {
    float x;
    float y;
    float z;
    float vx;
    float vy;
    float vz;
    std::uint32_t color;
};

struct Measurement {
    double milliseconds;
    double checksum;
};

using Clock = std::chrono::steady_clock;

Particle initial_particle(std::size_t index) {
    const float position = index % 1024;
    const float speed = (index % 17) / 32.0f;
    const std::uint32_t color = index;

    return {position, position + 1.0f, position + 2.0f,
            speed, speed + 0.25f, speed - 0.125f, color};
}

Measurement measure_aos(std::size_t count) {
    std::vector<Particle> particles(count);
    for (std::size_t i = 0; i < count; ++i) {
        particles[i] = initial_particle(i);
    }

    const auto start = Clock::now();
    for (Particle& particle : particles) {
        particle.x += particle.vx;
        particle.y += particle.vy;
        particle.z += particle.vz;
    }
    const auto end = Clock::now();

    double checksum = 0.0;
    for (const Particle& particle : particles) {
        checksum += particle.x;
        checksum += particle.y;
        checksum += particle.z;
    }

    const std::chrono::duration<double, std::milli> elapsed = end - start;
    return {elapsed.count(), checksum};
}

Measurement measure_soa(std::size_t count) {
    std::vector<float> x(count);
    std::vector<float> y(count);
    std::vector<float> z(count);
    std::vector<float> vx(count);
    std::vector<float> vy(count);
    std::vector<float> vz(count);
    std::vector<std::uint32_t> color(count);

    for (std::size_t i = 0; i < count; ++i) {
        const Particle particle = initial_particle(i);
        x[i] = particle.x;
        y[i] = particle.y;
        z[i] = particle.z;
        vx[i] = particle.vx;
        vy[i] = particle.vy;
        vz[i] = particle.vz;
        color[i] = particle.color;
    }

    const auto start = Clock::now();
    for (std::size_t i = 0; i < count; ++i) {
        x[i] += vx[i];
        y[i] += vy[i];
        z[i] += vz[i];
    }
    const auto end = Clock::now();

    double checksum = 0.0;
    for (std::size_t i = 0; i < count; ++i) {
        checksum += x[i];
        checksum += y[i];
        checksum += z[i];
    }

    const std::chrono::duration<double, std::milli> elapsed = end - start;
    return {elapsed.count(), checksum};
}

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: particles aos|soa N\n";
        return 1;
    }
    const std::string mode = argv[1];
    const std::size_t count = std::stoull(argv[2]);
    Measurement result;

    if (mode == "aos") {
        result = measure_aos(count);
    } else if (mode == "soa") {
        result = measure_soa(count);
    } else {
        std::cerr << "Choose aos or soa\n";
        return 1;
    }

    std::cout << mode << " N=" << count
              << " sizeof(Particle)=" << sizeof(Particle)
              << " step_ms=" << result.milliseconds
              << " checksum=" << std::setprecision(17) << result.checksum << '\n';
}
