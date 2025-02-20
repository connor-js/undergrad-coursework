# Defines probabilities
pvals <- c(0.01, 0.025, 0.05, 0.1, 0.5, 0.9, 0.95, 0.975, 0.99)

# Defines mean and standard deviation
mu <- 20
sigma <- 6

# Computes quantiles (xp) for N(20, 6)
xp <- qnorm(pvals, mean = mu, sd = sigma)

# Computes quantiles (zp) for standard normal distribution N(0, 1)
zp <- qnorm(pvals, mean = 0, sd = 1)

# Combines into a data frame for easy viewing
results <- data.frame(
  p = pvals,
  xp = xp,
  zp = zp
)

# Prints results
print(results)

# Plots results (xp vs zp)
plot(results$zp, results$xp,
     main = "Quantiles of N(20, 6) vs. Standard Normal Quantiles",
     xlab = "z_p (Standard Normal Quantiles)",
     ylab = "x_p (N(20,6) Quantiles)",
     pch = 16, col = "blue")

# Fits linear model of xp on zp
fit <- lm(xp ~ zp, data = results)

# Adds regression line in red
abline(fit, col = "red", lwd = 2)

# Prints summary of the linear model (to get slope and intercept)
summary(fit)
