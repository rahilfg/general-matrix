
#include <iostream>
#include <cassert>
#include "matrix.hpp"

int main() {
    using namespace mxx;

    // constexpr identity (evaluated at compile time)
    constexpr auto I3 = Mat<3>::identity();
    static_assert(I3.a[0] == 1.0 && I3.a[1] == 0.0, "I3 constexpr failed");

    // constexpr determinant for a 2x2
    constexpr Mat<2> M2{std::array<double,4>{ 1, 2, 3, 4 }};
    static_assert(det(M2) == -2.0, "det constexpr failed");

    // Interop with C library
    auto C_I3 = I3.to_c();
    std::cout << "trace(I3) via C = " << mat_trace(&C_I3) << "\n";
    assert(mat_is_identity_eps(&C_I3, 1e-12));
    mat_free(&C_I3);

    std::cout << "C++ demo OK\n";
    return 0;
}
