# SETUP
#_____________________________________________

# Loads the Library
library(readxl)

# Imports the entire data sheet and then creates new variable
# with just the salaries.
my_data <- read_excel("Salary.xlsx")
salary_column <- my_data$SALARY




# 5 NUMBER SALARARY SECTION
#_____________________________________________

# Creates and outputs the five number salary
five_num_summary <- fivenum(salary_column)
print(five_num_summary)




# PERCENTAGE ONE AND TWO SD FROM MEAN SECTION
#_____________________________________________

# Calculates SD and the mean
mean_value <- mean(salary_column)
sd_value <- sd(salary_column)

# Calculates percent of values one SD from mean and outputs
within_1sd <- salary_column >= (mean_value - sd_value) & salary_column <= (mean_value + sd_value)
percent_1sd <- mean(within_1sd) * 100

# Calculates percent of values one SD from mean and outputs
within_2sd <- salary_column >= (mean_value - 2 * sd_value) & salary_column <= (mean_value + 2 * sd_value)
percent_2sd <- mean(within_2sd) * 100

# Outputs the results
print(percent_1sd)
print(percent_2sd)




# TRANSFORMING TO MAKE NORMAL/GAUSSIAN
#_____________________________________________
# Create a NAMED list of transformations
adjusted_salary <- list(
  "Log" = log(salary_column),
  "Sqr" = salary_column^2,
  "Cub" = salary_column^3,
  "Sqrt" = sqrt(salary_column),
  "Cubrt" = salary_column^(1/3),
  "Inverse" = 1/(salary_column + 1e-6)  # Avoid division by zero
)

# Iterate over each transformation with its name
for (i in seq_along(adjusted_salary)) {
  transformation_name <- names(adjusted_salary)[i]
  transformed_data <- adjusted_salary[[i]]  # Get the transformed vector

  # Calculate mean and SD of the CURRENT transformed data
  mean_value <- mean(transformed_data, na.rm = TRUE)
  sd_value <- sd(transformed_data, na.rm = TRUE)

  # Calculate percentages
  within_1sd <- transformed_data >= (mean_value - sd_value) & transformed_data <= (mean_value + sd_value)
  percent_1sd <- mean(within_1sd, na.rm = TRUE) * 100

  within_2sd <- transformed_data >= (mean_value - 2 * sd_value) & transformed_data <= (mean_value + 2 * sd_value)
  percent_2sd <- mean(within_2sd, na.rm = TRUE) * 100

  # Print results with labels
  cat("\n", transformation_name, "Results:\n")
  cat("Within µ ± σ:", round(percent_1sd, 2), "%\n")
  cat("Within µ ± 2σ:", round(percent_2sd, 2), "%\n")
}