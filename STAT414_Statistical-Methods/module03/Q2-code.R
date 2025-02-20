# Loads libraries used
library(e1071)

# PART A **********************************************************
# *****************************************************************

# Sets parameters for gamma distribution
shape <- 3
scale <- 2

# Defines sample sizes
sample_sizes <- c(10, 100, 1000)

# Sets up plotting window for plots
par(mfrow = c(1, 3))

# Loops for each sample size
for (n in sample_sizes) {
  # Makes sample
  sample_data <- rgamma(n, shape = shape, scale = scale)

  # Creates density histogram
  hist(sample_data, probability = TRUE, 
       main = paste("n =", n),
       xlab = "x", col = "lightblue", border = "white")

  # Overlays theoretical gamma density curve
  curve(dgamma(x, shape = shape, scale = scale),
        col = "red", lwd = 2, add = TRUE)
}








# PART B **********************************************************
# *****************************************************************

# Generates sample with n = 1000
set.seed(123)
sample_1000 <- rgamma(1000, shape = shape, scale = scale)

# Computes sample mean and variance
sample_mean <- mean(sample_1000)
sample_variance <- var(sample_1000)

# Calculate the samples skew
sample_skew <- skewness(sample_1000)

# Coefficient of Variation (CV) is defined as standard deviation / mean
sample_cv <- sd(sample_1000) / sample_mean

# Theoretical values for Gamma distribution:
# Mean = shape * scale
# Variance = shape * scale^2
# Skewness = 2 / sqrt(shape)
# CV = sqrt(variance) / mean

theo_mean <- shape * scale                  # 6
theo_variance <- shape * scale^2            # 12
theo_skew <- 2 / sqrt(shape)                # approximately 1.155
theo_cv <- sqrt(theo_variance) / theo_mean  # sqrt(12)/6 = sqrt(3)/3

# Prints results
cat("Sample (n=1000) statistics:\n")
cat("Mean:", sample_mean, "\n")
cat("Variance:", sample_variance, "\n")
cat("Skewness:", sample_skew, "\n")
cat("Coefficient of Variation (CV):", sample_cv, "\n\n")

cat("Theoretical statistics:\n")
cat("Mean:", theo_mean, "\n")
cat("Variance:", theo_variance, "\n")
cat("Skewness:", theo_skew, "\n")
cat("Coefficient of Variation (CV):", theo_cv, "\n")









# PART C **********************************************************
# *****************************************************************

# Generates sample of 100000 observations
set.seed(456)
sample_large <- rgamma(100000, shape = shape, scale = scale)

# Plots density histogram with theoretical curve
hist(sample_large, probability = TRUE, 
     main = "n = 100000", 
     xlab = "x", col = "lightgreen", border = "white")
curve(dgamma(x, shape = shape, scale = scale), 
      col = "blue", lwd = 2, add = TRUE)

# Compute sample statistics for sample
large_mean <- mean(sample_large)
large_variance <- var(sample_large)
large_skew <- skewness(sample_large)
large_cv <- sd(sample_large) / large_mean

# Prints results for the large sample
cat("Large sample (n=100000) statistics:\n")
cat("Mean:", large_mean, "\n")
cat("Variance:", large_variance, "\n")
cat("Skewness:", large_skew, "\n")
cat("Coefficient of Variation (CV):", large_cv, "\n\n")

cat("Theoretical statistics:\n")
cat("Mean:", theo_mean, "\n")
cat("Variance:", theo_variance, "\n")
cat("Skewness:", theo_skew, "\n")
cat("Coefficient of Variation (CV):", theo_cv, "\n")
