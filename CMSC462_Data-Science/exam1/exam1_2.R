#1. Install and Import the tidyverse package (using code).
options(repos = "https://cran.rstudio.com/")
install.packages("tidyverse")
library(tidyverse)

#2. Set the current working directory to be your exam 1 directory (using code).
setwd("/Users/connorspc/Desktop/code")

#3. Import the winequality-red.csv file using read_delim. Note the delimiter in the input file is a semicolon (;) (must use code)
wine <- read_delim("winequality-red.csv", delim = ";")

#4. Plot a simple scatter plot (ggplot) using quality as the x and pH as the y. Add a trendline using geom_smooth with the method lm.
ggplot(wine, aes(x = quality, y = pH)) +
  geom_point() +
  geom_smooth(method = "lm") +
  labs(title = "pH vs Quality in Red Wine",
       x = "Quality",
       y = "pH",
       tag = "Exam 1 – Question 2")

#5. Does there appear to be a relationship between pH and Wine quality?

# The plot has a blue trend line that has a very slight downwards slope.
# Therefore their appears to be a weak negative relationship between the
# pH and wine quality.
# Overall suggesting that as wine quality increases pH decreases slightly,
# however the association is so slight that it is most likely not significant.