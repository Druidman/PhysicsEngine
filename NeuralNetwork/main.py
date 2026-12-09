from __future__ import annotations
import time

# learn how to make neural networks starting from one with mnist db




## For easy understanding no freaky like vectors/matrices for now

import pyarrow.parquet as pq
import pandas, io
from typing import List
from PIL import Image
from random import Random
import math
import matplotlib.pyplot as plt

import numpy as np

random = Random()



# some constant
LEARNING_RATE = 0.25
class Neuron:

  

  def __init__(self, current_layer: Layer):
    self.bias = 0.0

    self.connections: dict[Neuron, float] = {}
  
    self.a: float = 0
    self.z: float = 0
  
    self.gradient: float = 0
    self.current_layer = current_layer
    
    # construct connections

    
    if self.current_layer.previous_layer:
      std = 1 / math.sqrt(len(current_layer.previous_layer.neurons))
      
      for neuron in self.current_layer.previous_layer.neurons:
        
        self.connections[neuron] = random.uniform(-std, std)
        

    
  # we define: 
  # z = w*a.... + b
  # a = sig(z)

  def forward(self): 
    self.z = self.bias

    
    for conn in self.connections:
      
      self.z += self.connections[conn] * conn.a
   
    self.a = self.sigmoid(self.z)


  # activation func
  def sigmoid(self, val):
    return 1 / (1 + math.exp(-val))


class LayerType:
  INPUT_LAYER = 0
  HIDDEN_LAYER = 1
  OUTPUT_LAYER = 2
 
class Layer:




  def __init__(self, type: LayerType, neuron_count: int, previous_layer: Layer):
    self.next_layer: Layer | None = None
    self.previous_layer = previous_layer
    self.type = type
    self.neuron_count = neuron_count

    self.weights =  np.random.uniform(low=-1, high=1, size=(neuron_count, previous_layer.neuron_count)) if previous_layer != None else None
    self.neurons_a = np.zeros((neuron_count, 1))
    self.neurons_biases = np.zeros((neuron_count, 1))
    self.neurons_gradients = np.zeros((neuron_count, 1))

    # bias gradient is exactly the same as the neurons_gradients so just make a ref out of it
    self.biases_gradients = self.neurons_gradients
    self.weights_gradients = np.shape((neuron_count, previous_layer.neuron_count)) if previous_layer != None else None
    
    
    
    
  
  def forward(self):
    if self.type != LayerType.HIDDEN_LAYER and self.type != LayerType.OUTPUT_LAYER:      
      raise Exception('Cannot invoke forward pasn(ns on non hidden/output layer!')
    
    self.neurons_a = np.divide(1,1 + np.exp(np.negative(np.add(np.dot(self.weights, self.previous_layer.neurons_a), self.neurons_biases))))
    
    
    for i, a in enumerate(self.neurons_a):
      self.neurons_a[i] = self.hidden_activation_function(a)

    # output data
    if self.type == LayerType.OUTPUT_LAYER:
      return self.neurons_a
    
    return self.next_layer.forward()

  def inputData(self, data: list[float]):
    if self.type != LayerType.INPUT_LAYER:
      raise Exception('Cannot invoke inputData on non Input layer')
    
    for i, d in enumerate(data):
      self.neurons_a[i] = d
    
    return self.next_layer.forward()
  
  def hidden_activation_function(self, val):
    return 1 / (1 + np.exp(-val))

  def applyGradients(self,lr: float):
    if self.type != LayerType.INPUT_LAYER:
      self.weights -= self.weights_gradients * lr

    self.neurons_biases -= self.neurons_gradients * lr

    if self.previous_layer != None:
      self.previous_layer.applyGradients(lr)
    
  def calc_neuron_gradients(self, y):
    if self.type == LayerType.OUTPUT_LAYER:
      # short one
      # A * (1-A) * 2 * (A - y)
      self.neurons_gradients = self.neurons_a * (1-self.neurons_a) * 2 * (self.neurons_a - np.array(y).reshape(-1,1))
    else:
      # long one
      # A * (1-A) * sum([n.connections[neuron] * n.gradient for n in nextLayer.neurons])
      
      self.neurons_gradients = self.neurons_a * (1-self.neurons_a) * np.dot(self.next_layer.weights.T, self.next_layer.neurons_gradients)
   

  def backpropagate(self, y):
    if self.previous_layer == None:
      return
    # calc neuron gradients
    self.calc_neuron_gradients(y)

    # calc weight gradients
   
    self.weights_gradients = np.outer(self.neurons_gradients, self.previous_layer.neurons_a)
    # calc bias gradients
    # the same as neuron skip

    # go next (previous)
    self.previous_layer.backpropagate(y)

class DataSample:

  def __init__(self, image, label):
    self.image = image
    self.label = label

def calculate_cost(output: list[float], desired_output: list[float]):
  if (len(output) != len(desired_output)):
    raise Exception('Unmatched output and desired output formats')

  return sum([pow((output[i] - desired_output[i]), 2) for i in range(len(output))])


def calc_weight_gradient(fromNeuron: Neuron, toNeuron: Neuron):
  return fromNeuron.a * toNeuron.gradient

def calc_bias_gradient(neuron: Neuron):
  return 1 * neuron.gradient
# Load training data

print('Loading training data...')
trainDataFrame: pandas.DataFrame = pq.read_table('train.parquet').to_pandas()
trainData: list[DataSample] = []

print('Parsing training data...')
for i in range(len(trainDataFrame)):
  trainData.append(DataSample(Image.open(io.BytesIO(trainDataFrame.iloc[i]['image']['bytes'])), trainDataFrame.iloc[i]['label']))

print('Loading testing data...')
testDataFrame: pandas.DataFrame = pq.read_table('test.parquet').to_pandas()
testData: list[DataSample] = []

print('Parsing testing data...')
for i in range(len(testDataFrame)):
  testData.append(DataSample(Image.open(io.BytesIO(testDataFrame.iloc[i]['image']['bytes'])), testDataFrame.iloc[i]['label']))

print('Finished parsing.')



# create network
inputNeuronCount = 28*28 # 28x28 image
hiddenNeuronCount = 100 # just bc
outputNeuronCount =  10 # 0-9

inputLayer = Layer(LayerType.INPUT_LAYER, inputNeuronCount, None)

hiddenLayers: list[Layer] = []
for x in range(1):
  hiddenLayers.append(Layer(LayerType.HIDDEN_LAYER, hiddenNeuronCount, hiddenLayers[-1] if len(hiddenLayers) > 0 else inputLayer))

outputLayer = Layer(LayerType.OUTPUT_LAYER, outputNeuronCount, hiddenLayers[-1])

layers = [inputLayer, *hiddenLayers, outputLayer]
for i, layer in enumerate(layers):
  layer.next_layer = layers[i+1] if i<len(layers) - 1 else None


def runNetwork(sample: DataSample):
  #normalize
  inputData = [x/255 for x in list(sample.image.getdata())]
  # simple data making
  desiredOutput = [0,0,0,0,0,0,0,0,0,0]
  desiredOutput[sample.label] = 1

  # print('Starting forward pass...')
  # input data to network
  output = inputLayer.inputData(inputData)
  
  return output, desiredOutput, calculate_cost(output, desiredOutput)



# # Check if it runs
# for sample in trainData[:10]:
#   output, desiredOutput, cost = runNetwork(sample)
#   print(output)

# exit()


print('Training the network...')
graphData = []
costSum = 0
startTimeOfSingleSample = time.time()
X = 1000
# for i,sample in enumerate(trainData[:10000]):
for i,sample in enumerate(trainData):
  # print(f'Starting training on sample: {i}')
  
  output, desiredOutput, cost = runNetwork(sample)
  

  # learn
  # print('Starting backpropagation...')
  costSum += cost
  if i%X == 0:
    timeForSample = (time.time() - startTimeOfSingleSample) * 1000
    avgCostForLastX = costSum/X
    graphData.append((avgCostForLastX, i))
    print(f'Avg Cost for last {X} samples: {avgCostForLastX} after: {i} samples in: {timeForSample}ms')
    costSum = 0
    startTimeOfSingleSample = time.time()

  ## We have cost/loss so now we only need to compute gradients for each weight and bias with respect to the cost: dCost / (dW or dB)

  ## Just in case check lengths
  if len(layers[-1].neurons_a) != len(desiredOutput):
    print('Desired output length does not match the size of the last layer')
    exit()

  #backprop

  layers[-1].backpropagate(desiredOutput)

  # apply weight gradients
  ## minus because gradient refers to how function will increase and we want to decrease the cost so -

  layers[-1].applyGradients(LEARNING_RATE)

  

# finished training so dump the network into a file


x = [j[1] for j in graphData]
y = [j[0] for j in graphData]

fig, ax = plt.subplots()
ax.plot(x, y)
plt.show()
  
  
print('Testing the network...')
print('Calculating the accuracy...')
accuracy = 0
y_coords = []

x_coords = list(range(1,len(testData)+1))
score = 0
for i,sample in enumerate(testData):
  output, desiredOutput, cost = runNetwork(sample)
  

  correct_answer_index = 0
  for j,x in enumerate(desiredOutput):
    if x==1:
      correct_answer_index=j
      break;


  curr_max = 0
  curr_max_ind = 0
  for j,x in enumerate(output):
    if x > curr_max:
      curr_max_ind = j
      curr_max = x


  if curr_max_ind == correct_answer_index:
    accuracy+=1
  score = 100 * (accuracy/(i+1))
  y_coords.append(score)

  
print("Accuracy: ", score, " %")



fig, ax = plt.subplots()
ax.plot(x_coords, y_coords)
plt.show()
  











