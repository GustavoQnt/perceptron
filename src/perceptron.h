#ifndef PERCEPTRON_H
#define PERCEPTRON_H

typedef struct Perceptron {
    double w1;
    double w2;
    double b;
} Perceptron;

void perceptron_init(Perceptron *p, double w1, double w2, double b);
int perceptron_predict(const Perceptron *p, double x1, double x2);
int perceptron_train_or(Perceptron *p, int epochs, double lr);

#endif
