% Opens grades for reading
fid = fopen('grades.txt', 'r');

% Loads scores for using then closes file
scores = fscanf(fid, '%*s %f %f', [2 inf]);
scores = scores'; % transpose the rows to columns
fclose(fid);

% Opens the file for editing and sets up count for looping
% through the grades
fid = fopen('averages.txt', 'w');
count = size(scores,1);


% Loops through each of the grades
for i = 1 : count
    % Calculates and outputs grades to file
    ave = (scores(i,1) + scores(i,2))/2;
    fprintf(fid, 'Student # %i: average score = %.2f\n', i, ave);
end

% Closes the file
fclose(fid);