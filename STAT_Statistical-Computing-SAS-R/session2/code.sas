
/* Question 1 */
proc import datafile='Project1data.xls'
out=dataset1 dbms=xls replace;
getnames=yes;
run;

/* Question 2 */
proc sort data=dataset1;
by Age;
run;

/* Question 3 */
data dataset2;
set dataset1;
drop Heart_Disease;
drop Diabetic;
run;

/* Question 4 */
data dataset3;
set dataset2;
where Lung_Cancer=1;
run;

/* Question 5 */
data dataset4;
input Respondent_ID Age BMI Gender_Male_1 Smoke_a_day Smoker Exercise_minutes_a_day Lung_cancer;
cards;
817	50	21	1	0	0	15	0
818	42	22	.	.	1	60	0
819	45	23	0	1	1	60	0
820	51	22	1	0	0	30	0
;
run;

/* Question 6 */
data dataset5;
set dataset3 dataset4;
run;

/* Question 7 */
data dataset6;
set dataset5;
if BMI>24 then Overweight=1;
else Overweight=0;
Weekly_exercise = (Exercise_minutes_a_day * 7) / 60;
run;

/* Question 8 */
proc means data=dataset1 min q1 median q3 max;
var Age BMI Exercise_minutes_a_day;
run;

proc freq data=dataset1;
tables Gender_Male_1 Smoker;
run;

proc ttest data=dataset1 H0=24;
var BMI;
run;

proc ttest data=dataset1;
class Smoker;
var BMI;
run;

proc freq data=dataset1;
tables Gender_Male_1*Smoker /chisq;
run;

proc corr data=dataset1;
var Age BMI Exercise_minutes_a_day;
run;

proc reg data=dataset1;
model BMI = Age Exercise_minutes_a_day;
run;

