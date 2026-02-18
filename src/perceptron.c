#include "perceptron.h"

#include <stdlib.h>

void perceptron_init(Perceptron *p, double w1, double w2, double b) {
    if (p == NULL) {
        return;
    }
    p->w1 = w1;
    p->w2 = w2;
    p->b = b;
}

int perceptron_predict(const Perceptron *p, double x1, double x2) {
    double sum;

    if (p == NULL) {
        return 0;
    }

    sum = (p->w1 * x1) + (p->w2 * x2) + p->b;
    return sum >= 0.0 ? 1 : 0;
}

int perceptron_train_or(Perceptron *p, int epochs, double lr) {
    static const double inputs[4][2] = {
        {0.0, 0.0},
        {0.0, 1.0},
        {1.0, 0.0},
        {1.0, 1.0}
    };
    static const int labels[4] = {0, 1, 1, 1};

    int epoch;

    if (p == NULL || epochs <= 0 || lr <= 0.0) {
        return 0;
    }

    for (epoch = 1; epoch <= epochs; ++epoch) {
        int total_error = 0;
        int i;

        for (i = 0; i < 4; ++i) {
            int prediction = perceptron_predict(p, inputs[i][0], inputs[i][1]);
            int error = labels[i] - prediction;

            p->w1 += lr * (double)error * inputs[i][0];
            p->w2 += lr * (double)error * inputs[i][1];
            p->b += lr * (double)error;

            total_error += abs(error);
        }

        if (total_error == 0) {
            return epoch;
        }
    }

    return epochs;
}
