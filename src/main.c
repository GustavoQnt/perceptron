#include "perceptron.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEFAULT_EPOCHS 20
#define DEFAULT_LR 0.1

typedef struct Options {
    int train;
    int no_menu;
    int has_predict;
    double predict_x1;
    double predict_x2;
    int epochs;
    double lr;
} Options;

static void print_usage(const char *program) {
    printf("Usage: %s [options]\n", program);
    printf("Options:\n");
    printf("  --train                Train the perceptron with OR dataset.\n");
    printf("  --epochs N             Number of epochs (default: %d).\n", DEFAULT_EPOCHS);
    printf("  --lr X                 Learning rate (default: %.2f).\n", DEFAULT_LR);
    printf("  --predict X1 X2        Predict a single sample and exit.\n");
    printf("  --no-menu              Run without interactive menu.\n");
    printf("  --help                 Show this help.\n");
}

static int parse_int_arg(const char *value, int *out) {
    char *end = NULL;
    long parsed;

    errno = 0;
    parsed = strtol(value, &end, 10);
    if (errno != 0 || end == value) {
        return 0;
    }
    while (*end != '\0' && isspace((unsigned char)*end)) {
        end++;
    }
    if (*end != '\0') {
        return 0;
    }
    if (parsed <= 0 || parsed > 1000000) {
        return 0;
    }

    *out = (int)parsed;
    return 1;
}

static int parse_double_arg(const char *value, double *out) {
    char *end = NULL;
    double parsed;

    errno = 0;
    parsed = strtod(value, &end);
    if (errno != 0 || end == value) {
        return 0;
    }
    while (*end != '\0' && isspace((unsigned char)*end)) {
        end++;
    }
    if (*end != '\0') {
        return 0;
    }

    *out = parsed;
    return 1;
}

static int parse_args(int argc, char **argv, Options *opts) {
    int i;

    for (i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--train") == 0) {
            opts->train = 1;
        } else if (strcmp(argv[i], "--no-menu") == 0) {
            opts->no_menu = 1;
        } else if (strcmp(argv[i], "--epochs") == 0) {
            if (i + 1 >= argc || !parse_int_arg(argv[i + 1], &opts->epochs)) {
                fprintf(stderr, "Invalid value for --epochs.\n");
                return 0;
            }
            i++;
        } else if (strcmp(argv[i], "--lr") == 0) {
            if (i + 1 >= argc || !parse_double_arg(argv[i + 1], &opts->lr) || opts->lr <= 0.0) {
                fprintf(stderr, "Invalid value for --lr.\n");
                return 0;
            }
            i++;
        } else if (strcmp(argv[i], "--predict") == 0) {
            opts->has_predict = 1;
            if (i + 2 >= argc ||
                !parse_double_arg(argv[i + 1], &opts->predict_x1) ||
                !parse_double_arg(argv[i + 2], &opts->predict_x2)) {
                fprintf(stderr, "Invalid values for --predict.\n");
                return 0;
            }
            i += 2;
        } else if (strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            exit(0);
        } else {
            fprintf(stderr, "Unknown option: %s\n", argv[i]);
            return 0;
        }
    }

    return 1;
}

static void print_weights(const Perceptron *p) {
    printf("Weights: w1=%.4f, w2=%.4f, b=%.4f\n", p->w1, p->w2, p->b);
}

static void print_or_table(const Perceptron *p) {
    static const int inputs[4][2] = {
        {0, 0},
        {0, 1},
        {1, 0},
        {1, 1}
    };
    int i;

    printf("OR table predictions:\n");
    printf("x1 x2 | y_hat\n");
    printf("------------\n");
    for (i = 0; i < 4; ++i) {
        int y_hat = perceptron_predict(p, (double)inputs[i][0], (double)inputs[i][1]);
        printf(" %d  %d |   %d\n", inputs[i][0], inputs[i][1], y_hat);
    }
}

static int prompt_line(const char *message, char *buffer, size_t size) {
    printf("%s", message);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }
    return 1;
}

static int prompt_int(const char *message, int *out) {
    char line[128];
    if (!prompt_line(message, line, sizeof(line))) {
        return 0;
    }
    return parse_int_arg(line, out);
}

static int prompt_double(const char *message, double *out) {
    char line[128];
    if (!prompt_line(message, line, sizeof(line))) {
        return 0;
    }
    return parse_double_arg(line, out);
}

static void run_menu(Perceptron *p, int epochs, double lr) {
    int running = 1;

    while (running) {
        int option = 0;
        printf("\n=== Perceptron OR (1 neuron) ===\n");
        printf("1) Train model\n");
        printf("2) Show weights\n");
        printf("3) Predict custom input\n");
        printf("4) Show OR table\n");
        printf("5) Exit\n");

        if (!prompt_int("Choose an option: ", &option)) {
            printf("Invalid option. Try again.\n");
            continue;
        }

        switch (option) {
            case 1: {
                int used_epochs = perceptron_train_or(p, epochs, lr);
                printf("Training finished in %d epoch(s).\n", used_epochs);
                print_weights(p);
                break;
            }
            case 2:
                print_weights(p);
                break;
            case 3: {
                double x1;
                double x2;
                int y_hat;
                if (!prompt_double("Enter x1: ", &x1) || !prompt_double("Enter x2: ", &x2)) {
                    printf("Invalid input. Use numbers.\n");
                    break;
                }
                y_hat = perceptron_predict(p, x1, x2);
                printf("Prediction for (%.3f, %.3f): %d\n", x1, x2, y_hat);
                break;
            }
            case 4:
                print_or_table(p);
                break;
            case 5:
                running = 0;
                break;
            default:
                printf("Invalid option. Try again.\n");
                break;
        }
    }
}

int main(int argc, char **argv) {
    Options opts;
    Perceptron p;

    opts.train = 0;
    opts.no_menu = 0;
    opts.has_predict = 0;
    opts.predict_x1 = 0.0;
    opts.predict_x2 = 0.0;
    opts.epochs = DEFAULT_EPOCHS;
    opts.lr = DEFAULT_LR;

    if (!parse_args(argc, argv, &opts)) {
        print_usage(argv[0]);
        return 1;
    }

    perceptron_init(&p, 0.0, 0.0, 0.0);

    if (opts.no_menu || opts.has_predict) {
        if (opts.train || opts.has_predict || (!opts.has_predict && !opts.train)) {
            int used_epochs = perceptron_train_or(&p, opts.epochs, opts.lr);
            printf("Training finished in %d epoch(s).\n", used_epochs);
            print_weights(&p);
        }

        if (opts.has_predict) {
            int y_hat = perceptron_predict(&p, opts.predict_x1, opts.predict_x2);
            printf("Prediction: %d\n", y_hat);
        } else {
            print_or_table(&p);
        }

        return 0;
    }

    run_menu(&p, opts.epochs, opts.lr);
    return 0;
}
