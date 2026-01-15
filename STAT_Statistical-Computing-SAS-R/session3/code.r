# Task 1: Converts cm to inches
conv1 <- function(centimeters) {
  inches <- centimeters / 2.54
  return(inches)
}



# Task 2: Converts cm to inches, feet, meters
conv2 <- function(centimeters) {
  inches <- centimeters / 2.54
  feet <- inches / 12
  meters <- centimeters / 100
  return(list(inches = inches, feet = feet, meters = meters))
}



# Task 3: Converts cm to inches and checks for negative
conv3 <- function(centimeters) {
  if (centimeters < 0) {
    print("Error: Input is negative")
  } else {
    inches <- centimeters / 2.54
    return(inches)
  }
}



# Task 4: Performs matrix operations
mat1 <- function(matrix_input) {
  # Sums elements
  matrix_sum <- sum(matrix_input)

  # Multiplies matrix with transpose
  matrix_product <- matrix_input %*% t(matrix_input)

  # Inverts product matrix
  matrix_inverse <- solve(matrix_product)
  return(list(sum = matrix_sum, product = matrix_product, inverse = matrix_inverse))
}



# Task 5: Performs matrix operations with check there is matrix
mat2 <- function(matrix_input) {
  # Checks if input is a matrix
  if (is.matrix(matrix_input) == FALSE) {
    print("Error: Input not matrix")

    # If input is a matrix, performs matrix operations
  } else {
    matrix_sum <- sum(matrix_input)
    matrix_product <- matrix_input %*% t(matrix_input)
    matrix_inverse <- solve(matrix_product)
    return(list(sum = matrix_sum, product = matrix_product, inverse = matrix_inverse))
  }
}



# Task 6: Generates group 1 sample
set.seed(1)
group1 <- rnorm(100, mean = 20, sd = 5)



# Task 7: Generates group 2 samples
set.seed(1)
group2 <- rnorm(100, mean = 25, sd = 5)



# Task 8: Plots overlapping histograms
# Resets plot area
par(mfrow = c(1, 1))

# Plots group1 in red
hist(group1, col = rgb(1, 0, 0, 0.5))

# Plots group2 in blue
hist(group2, col = rgb(0, 0, 1, 0.5), add = TRUE)



# Task 9: Plots two histograms on same panel
par(mfrow = c(1, 2))
hist(group1, col = "red")
hist(group2, col = "blue")



# Task 10: Plots histogram with density curve
par(mfrow = c(1, 1))
hist(group1, freq = FALSE, col = "lightblue")
curve(dnorm(x, mean = 20, sd = 5), add = TRUE, col = "red")



# Task 11: Tests means difference
t.test(group1, group2)
