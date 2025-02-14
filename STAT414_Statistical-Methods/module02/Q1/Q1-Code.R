# Loads festival data in splitting by tab
data <- read.table("DownloadFestival.dat", header = TRUE, sep = "\t")

# Grabs hygene scores for each day
day1 <- data$day1
day2 <- data$day2
day3 <- data$day3

# Graphs the Boxplots
boxplot(day1, main = "Boxplot Hygene Scores For Day 1", xlab = "Hygene Score")
boxplot(day2, main = "Boxplot Hygene Scores For Day 2", xlab = "Hygene Score")
boxplot(day3, main = "Boxplot Hygene Scores For Day 3", xlab = "Hygene Score")

# Assuming day1, day2, and day3 are already defined
days <- list(day1, day2, day3)

# Graphs day 1,2 and 3 with a normal curve
for(i in seq_along(days)) {
  d <- days[[i]]

  # Plot the histogram for the current day's data
  hist(d, probability = TRUE, main = paste("Histogram Hygiene Scores For Day", i), xlab = "Hygiene Score", breaks = 40, col = "lightblue", border = "white")

  # Calculates mean and standard deviation
  # Creates sequence of x-values covering the range of the data
  # Computes normal density values for x-values
  # Adds normal curve to histogram
  m <- mean(d, na.rm = TRUE)
  s <- sd(d, na.rm = TRUE)
  xfit <- seq(min(d, na.rm = TRUE), max(d, na.rm = TRUE), length = 100)
  yfit <- dnorm(xfit, mean = m, sd = s)
  lines(xfit, yfit, col = "red", lwd = 2)
}

# Set up a plotting area with three panels side by side
par(mfrow = c(1, 3))

# Q-Q plot for day1
qqnorm(day1, main = "Q-Q Plot for Day 1")
qqline(day1, col = "red")

# Q-Q plot for day2
qqnorm(day2, main = "Q-Q Plot for Day 2")
qqline(day2, col = "red")

# Q-Q plot for day3
qqnorm(day3, main = "Q-Q Plot for Day 3")
qqline(day3, col = "red")

