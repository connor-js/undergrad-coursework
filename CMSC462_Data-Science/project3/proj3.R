# ***************************************************************************
# Setup
# ***************************************************************************
# Load libraries
library(RMySQL)
library(e1071)

# Sets up connection
db_user <- "root"
db_password <- ""
db_name <- "proj3"
db_host <- "127.0.0.1"
db_port <- 3306

# Connects to database
mydb <- dbConnect(
  MySQL(),
  user = db_user,
  password = db_password,
  dbname = db_name,
  host = db_host,
  port = db_port,
  socket = "/Applications/XAMPP/xamppfiles/var/mysql/mysql.sock"
)



# ***************************************************************************
# Descriptive Statistical Analysis
# ***************************************************************************
# Calculates loan amount stats
loan_amount_query <- "
SELECT
  'loan_amnt' AS field,
  AVG(loan_amnt) AS mean,
  MIN(loan_amnt) AS min,
  MAX(loan_amnt) AS max,
  STDDEV(loan_amnt) AS std_dev
FROM lending;
"
loan_amount_stats <- dbGetQuery(mydb, loan_amount_query)


# Calculates annual income stats
annual_inc_query <- "
SELECT
  'adjusted_annual_inc' AS field,
  AVG(adjusted_annual_inc) AS mean,
  MIN(adjusted_annual_inc) AS min,
  MAX(adjusted_annual_inc) AS max,
  STDDEV(adjusted_annual_inc) AS std_dev
FROM lending;
"
annual_inc_stats <- dbGetQuery(mydb, annual_inc_query)


# Calculates DTI stats
dti_query <- "
SELECT
  'dti' AS field,
  AVG(dti) AS mean,
  MIN(dti) AS min,
  MAX(dti) AS max,
  STDDEV(dti) AS std_dev
FROM lending;
"
dti_stats <- dbGetQuery(mydb, dti_query)

# Gets built in summary for each variable and outputs
query <- "SELECT * FROM lending;"
lending_df <- dbGetQuery(mydb, query)
summary(lending_df$loan_amnt)
summary(lending_df$adjusted_annual_inc)
summary(lending_df$dti)

# Ouputs SQL calculated stats
loan_amount_stats
annual_inc_stats
dti_stats

# Disconnects
dbDisconnect(mydb)



# ***************************************************************************
# Machine Learning Models
# ***************************************************************************
# Prepares target variable as factor
lending_df$loan_default_factor <- as.factor(lending_df$loan_default)

# Defines model formula
model_formula <- loan_default_factor ~ loan_amnt + adjusted_annual_inc + dti + pub_rec_bankruptcies

# Builds multiple regression model
regression_model <- lm(loan_default ~ loan_amnt + adjusted_annual_inc + dti + pub_rec_bankruptcies, data = lending_df)
summary(regression_model)

# Builds naive bayes model
naive_bayes_model <- naiveBayes(model_formula, data = lending_df)
naive_bayes_model
