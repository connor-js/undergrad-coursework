# Loads required library and data
library(EnvStats)
data(EPA.92c.copper1.df)

# *****************************************************************
# Question 1: Determining sample size for copper concentration data
# *****************************************************************

# Extracts and processes background well data
well1_data <- EPA.92c.copper1.df$Copper[EPA.92c.copper1.df$Well == 1]
well2_data <- EPA.92c.copper1.df$Copper[EPA.92c.copper1.df$Well == 2]
background_data <- c(well1_data, well2_data)
n1 <- length(well1_data)
n2 <- length(well2_data)

# Calculates pooled standard deviation with different means
mean1 <- mean(well1_data)
mean2 <- mean(well2_data)
pooled_sd <- sqrt(sum((well1_data - mean1)^2 + (well2_data - mean2)^2) / (n1 + n2 - 2))

cat("\nQuestion 1 Results:\n")
cat("Pooled Standard Deviation:", round(pooled_sd, 2), "ppb\n\n")

# Part a: Calculates sample size with equal samples in wells
result_a <- ciNormN(half.width = 5,
                   sigma.hat = pooled_sd,
                   conf.level = 0.95)

cat("Part a Results:\n")
cat("Required sample size for each well:", ceiling(result_a), "\n\n")

# Part b: Calculates compliance well sample size with n2 = 12
z_value <- qnorm(0.975)
n1_b <- ceiling((z_value * pooled_sd / 5)^2 * (1 + 1/12))

cat("Part b Results:\n")
cat("Required sample size for compliance well (with n2 = 12):", n1_b, "\n")




# *****************************************************************
# Question 2: Sample size calculation for the proportion estimation
# *****************************************************************

get_ci_width <- function(n) {
  test <- prop.test(round(0.50 * n), n, conf.level = 0.95, correct = FALSE)
  ci <- test$conf.int
  return(ci[2] - ci[1])
}

# Finds required sample size through iteration
n <- 100
target_width <- 0.06
width <- get_ci_width(n)

while(width > target_width) {
  n <- n + 10
  width <- get_ci_width(n)
}

# Outputs results and verification
cat("\nQuestion 2 Results:\n")
cat("Required sample size:", n, "\n")
cat("Actual confidence interval width:", round(width, 4), "\n")
cat("Actual margin of error (half-width):", round(width/2 * 100, 2), "percentage points\n")

test <- prop.test(round(0.50 * n), n, conf.level = 0.95, correct = FALSE)
ci <- test$conf.int
cat("\nVerification:\n")
cat("95% Confidence Interval: [", round(ci[1] * 100, 1), "%, ", round(ci[2] * 100, 1), "%]\n", sep="") 