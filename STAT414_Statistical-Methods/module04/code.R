# Q1) A ***************************************************
#  ********************************************************

# Sets simulation parameters.
set.seed(123)
simsize <- 10000      # Number of samples
sampsize <- 16        # Sample size for simulations

# Generate 10,000 random samples
samples <- as.data.frame(matrix(rnorm(simsize * sampsize, mean = 10, sd = 2), ncol = sampsize))
rownames(samples) <- paste("sample", 1:simsize, sep = "")
colnames(samples) <- paste("obs", 1:sampsize, sep = "")

# Compute sample statistics
sample_stats <- data.frame(
  min    = apply(samples, 1, min),
  median = apply(samples, 1, median),
  max    = apply(samples, 1, max),
  mean   = apply(samples, 1, mean)
)















# Q1) B ***************************************************
#  ********************************************************

# Summarizes sampling distributions
summary_stats <- summary(sample_stats)
print(summary_stats)

# Sets up 2x2 plotting area
par(mfrow = c(2, 2))

# Plots histogram for Minimum
hist(sample_stats$min, prob = TRUE, main = "Histogram of Minimum", xlab = "Minimum")


# Plots histogram for Median
hist(sample_stats$median, prob = TRUE, main = "Histogram of Median", xlab = "Median")


# Plots histogram for Maximum
hist(sample_stats$max, prob = TRUE, main = "Histogram of Maximum", xlab = "Maximum")


# Plots histogram for Mean
hist(sample_stats$mean, prob = TRUE, main = "Histogram of Mean", xlab = "Mean")
curve(dnorm(x, mean = mean(sample_stats$mean), sd = sd(sample_stats$mean)),
      add = TRUE, col = "red", lwd = 2)












# Q1) D ***************************************************
#  ********************************************************

# Sets larger sample size
sampsize_large <- 200

# Generate samples with new larger sample size
samples_large <- as.data.frame(matrix(rnorm(simsize * sampsize_large, mean = 10, sd = 2), ncol = sampsize_large))
rownames(samples_large) <- paste("sample", 1:simsize, sep = "")
colnames(samples_large) <- paste("obs", 1:sampsize_large, sep = "")

# Computes summary statistics (same as previously)
sample_stats_large <- data.frame(
  min    = apply(samples_large, 1, min),
  median = apply(samples_large, 1, median),
  max    = apply(samples_large, 1, max),
  mean   = apply(samples_large, 1, mean)
)

# Summarizes larger sample statistics
summary_stats_large <- summary(sample_stats_large)
print(summary_stats_large)

# Set up a 2x2 plotting area for the larger sample histograms
par(mfrow = c(2, 2))

# Histogram for Minimum
hist(sample_stats_large$min, prob = TRUE, main = "Histogram of Minimum (Large Sample)", xlab = "Minimum")

# Histogram for Median
hist(sample_stats_large$median, prob = TRUE, main = "Histogram of Median (Large Sample)", xlab = "Median")

# Histogram for Maximum
hist(sample_stats_large$max, prob = TRUE, main = "Histogram of Maximum (Large Sample)", xlab = "Maximum")

# Histogram for Mean
hist(sample_stats_large$mean, prob = TRUE, main = "Histogram of Mean (Large Sample)", xlab = "Mean")
curve(dnorm(x, mean = mean(sample_stats_large$mean), sd = sd(sample_stats_large$mean)),
      add = TRUE, col = "red", lwd = 2)






# Q2) *****************************************************
# *********************************************************

# Set parameters for the lognormal distribution
sdlog <- 0.2
meanlog <- log(10) - (sdlog^2) / 2  # ensures mean ≈ 10

# Set simulation parameters
set.seed(123)      # for reproducibility
n_sim <- 10000     # number of simulations

#### Simulation for Sample Size n = 16 ####
sample_size1 <- 16

# Initialize storage for statistics
results_16 <- data.frame(mean = numeric(n_sim),
                         median = numeric(n_sim),
                         min = numeric(n_sim),
                         max = numeric(n_sim))

# Generate samples and compute statistics
for (i in 1:n_sim) {
  sample <- rlnorm(sample_size1, meanlog = meanlog, sdlog = sdlog)
  results_16$mean[i]   <- mean(sample)
  results_16$median[i] <- median(sample)
  results_16$min[i]    <- min(sample)
  results_16$max[i]    <- max(sample)
}

# Print summary statistics for n = 16
summary_16 <- summary(results_16)
print(summary_16)

# Plot histograms for sample size 16
par(mfrow = c(2, 2))
hist(results_16$mean, main = "Histogram of Sample Means (n = 16)", xlab = "Mean")
hist(results_16$median, main = "Histogram of Sample Medians (n = 16)", xlab = "Median")
hist(results_16$min, main = "Histogram of Sample Minimums (n = 16)", xlab = "Minimum")
hist(results_16$max, main = "Histogram of Sample Maximums (n = 16)", xlab = "Maximum")

#### Simulation for Larger Sample Size n = 64 ####
sample_size2 <- 64

# Initialize storage for statistics
results_64 <- data.frame(mean = numeric(n_sim),
                         median = numeric(n_sim),
                         min = numeric(n_sim),
                         max = numeric(n_sim))

# Generate samples and compute statistics
for (i in 1:n_sim) {
  sample <- rlnorm(sample_size2, meanlog = meanlog, sdlog = sdlog)
  results_64$mean[i]   <- mean(sample)
  results_64$median[i] <- median(sample)
  results_64$min[i]    <- min(sample)
  results_64$max[i]    <- max(sample)
}

# Print summary statistics for n = 64
summary_64 <- summary(results_64)
print(summary_64)

# Plot histograms for sample size 64
par(mfrow = c(2, 2))
hist(results_64$mean, main = "Histogram of Sample Means (n = 64)", xlab = "Mean")
hist(results_64$median, main = "Histogram of Sample Medians (n = 64)", xlab = "Median")
hist(results_64$min, main = "Histogram of Sample Minimums (n = 64)", xlab = "Minimum")
hist(results_64$max, main = "Histogram of Sample Maximums (n = 64)", xlab = "Maximum")
