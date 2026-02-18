# Perceptron (C, 1 neuron)

Simple learning project in C to help you get back to enjoying programming, implementing a single-neuron perceptron trained on the OR logic gate.

## Requirements

- GCC
- Make

## Build

```bash
make build
```

## Run

Interactive menu (default):

```bash
./perceptron
```

Direct mode (no menu):

```bash
./perceptron --no-menu --train
```

Predict one sample directly:

```bash
./perceptron --no-menu --train --predict 1 0
```

## CLI options

- `--train`: train the model with OR dataset
- `--epochs N`: training epochs (default: 20)
- `--lr X`: learning rate (default: 0.1)
- `--predict X1 X2`: predict one input
- `--no-menu`: disable interactive mode
- `--help`: show usage

## Notes

- Inputs for OR training are fixed to:
  - `(0,0) -> 0`
  - `(0,1) -> 1`
  - `(1,0) -> 1`
  - `(1,1) -> 1`
- Activation is binary step: output `1` when sum >= 0, otherwise `0`.
