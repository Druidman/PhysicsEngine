# simulation for a single layer of my proposed optimization
import numpy as np

## WE define connection as a prev_a * weight = curr

CURRENT_LAYER_NEURONS = 2
PREVIOUS_LAYER_NEURONS = 2

# LAYER 1
previous_layer_neurons_a = np.random.rand(PREVIOUS_LAYER_NEURONS, 1)
print(previous_layer_neurons_a)
weights = np.random.rand(CURRENT_LAYER_NEURONS, PREVIOUS_LAYER_NEURONS)
print(weights)
current_layer_product = np.dot(weights, previous_layer_neurons_a)

current_biases = np.random.rand(CURRENT_LAYER_NEURONS, 1)
print(current_biases)
current_layer_neurons_a = np.add(current_layer_product, current_biases)

print(current_layer_neurons_a)

