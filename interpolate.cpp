#include <stdio.h>
#include <stdint.h>
#include <memory>

namespace Method {
    enum : uint8_t {
        Lagrange = 1,
        Newtone
    };
}

float interpolate_lagrange(float x, uint32_t n, float xs[], float ys[]) {
    float L = 0.0f;
    for (uint32_t j = 0; j < n; ++j) {
        float l = 1.0;
        for (uint32_t i = 0; i < n; ++i) {
            if (i == j) continue;
            l *= (x - xs[i]) / (xs[j] - xs[i]);
        }
        L += ys[j] * l;
    }
    return L;
}

float interpolate_newtone(float x, uint32_t n, float xs[], float ys[]) {
    uint32_t idx0 = 0;
    uint32_t idx1 = 1;
    uint32_t idx2 = 2;

    float minDiff1 = std::abs(x - xs[0]);
    float minDiff2 = std::abs(x - xs[1]);
    float minDiff3 = std::abs(x - xs[2]);

    if (minDiff1 > minDiff2)
        std::swap(minDiff1, minDiff2);
    if (minDiff2 > minDiff3)
        std::swap(minDiff2, minDiff3);
    if (minDiff1 > minDiff2)
        std::swap(minDiff1, minDiff2);

    for (uint32_t i = 3; i < n; ++i) {
        float diff = std::abs(xs[i] - x);
        if (diff < minDiff1) {
            minDiff3 = minDiff2;
            idx2 = idx1;
            minDiff2 = minDiff1;
            idx1 = idx0;
            minDiff1 = diff;
            idx0 = i;
        } else if (diff < minDiff2) {
            minDiff3 = minDiff2;
            idx2 = idx1;
            minDiff2 = diff;
            idx1 = i;
        } else if (diff < minDiff3) {
            minDiff3 = diff;
            idx2 = i;
        }
    }

    if (idx0 > idx1)
        std::swap(idx0, idx1);
    if (idx1 > idx2)
        std::swap(idx1, idx2);
    if (idx0 > idx1)
        std::swap(idx0, idx1);

    float x0 = xs[idx0]; float y0 = ys[idx0];
    float x1 = xs[idx1]; float y1 = ys[idx1];
    float x2 = xs[idx2]; float y2 = ys[idx2];

    float f01 = (y1 - y0) / (x1 - x0);
    float f12 = (y2 - y1) / (x2 - x1);
    float f012 = (f12 - f01) / (x2 - x0);

    return y0 + f01 * (x - x0) + f012 * (x - x0) * (x - x1);
}

int main() {
    uint8_t method = Method::Lagrange;
    uint32_t n = 0;
    float x = 0.0f;
    std::unique_ptr<float[]> xs(new float[n]);
    std::unique_ptr<float[]> ys(new float[n]);

    printf("method: (Lagrange - 1, Newtone - 2): ");
    scanf("%hhu", &method);
    if (method != 1 && method != 2)
        return 1;
    scanf("%u", &n);

    printf("--------------------\n");
    for (uint32_t i = 0; i < n; ++i) {
        printf("x_%u: ", i+1);
        scanf("%f", &xs[i]);
        printf("y_%u: ", i+1);
        scanf("%f", &ys[i]);
    }
    printf("--------------------\n");

    printf("x: ");
    scanf("%f", &x);

    if (method == Method::Lagrange) {
        float L = interpolate_lagrange(x, n, xs.get(), ys.get());
        printf("L(%f) = %f\n", x, L);
    } else if (method == Method::Newtone) {
        float P = interpolate_newtone(x, n, xs.get(), ys.get());
        printf("P(%f) = %f\n", x, P);
    }

    return 0;
}
