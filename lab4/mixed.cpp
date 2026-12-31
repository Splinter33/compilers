#include <cstddef>
#include <iostream>

struct Mixed {
    char a;
    int b;
    char c;
    double d;
    short e;
};

#pragma pack(push, 1)
struct MixedPacked {
    char a;
    int b;
    char c;
    double d;
    short e;
};
#pragma pack(pop)

int main() {
    std::cout << "Mixed size: " << sizeof(Mixed) << " bytes\n";
    std::cout << "Mixed alignment: " << alignof(Mixed) << '\n';
    std::cout << "Mixed offsets: a=" << offsetof(Mixed, a)
              << ", b=" << offsetof(Mixed, b)
              << ", c=" << offsetof(Mixed, c)
              << ", d=" << offsetof(Mixed, d)
              << ", e=" << offsetof(Mixed, e) << "\n\n";

    std::cout << "MixedPacked size: " << sizeof(MixedPacked) << " bytes\n";
    std::cout << "MixedPacked alignment: " << alignof(MixedPacked) << '\n';
    std::cout << "MixedPacked offsets: a=" << offsetof(MixedPacked, a)
              << ", b=" << offsetof(MixedPacked, b)
              << ", c=" << offsetof(MixedPacked, c)
              << ", d=" << offsetof(MixedPacked, d)
              << ", e=" << offsetof(MixedPacked, e) << "\n\n";

    alignas(double) MixedPacked packed{};
    const auto field_sizes = sizeof(packed.a) + sizeof(packed.b) + sizeof(packed.c)
                           + sizeof(packed.d) + sizeof(packed.e);
    const double* address = &packed.d;

    std::cout << "Sum of field sizes: " << field_sizes << " bytes\n";
    std::cout << "Address of packed d: " << address << '\n';
    std::cout << "Address of packed d modulo alignof(double): "
              << offsetof(MixedPacked, d) % alignof(double) << '\n';
}
