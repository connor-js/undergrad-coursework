% PART A
function resultMatrix = mult_for(dimensionSize)
    % Initializes square matrix with zeros
    resultMatrix = zeros(dimensionSize, dimensionSize); 
    
    % Populates matrix using nested loops
    for row = 1:dimensionSize
        for column = 1:dimensionSize
            resultMatrix(row, column) = 1 / (row + column - 1);
        end
    end
end

% PART B
function resultMatrix = mult_vec(dimensionSize)
    % Creates vectors for indices
    % i is a column vector (1 to n)
    % j is a row vector (1 to n)
    i = (1:dimensionSize)';
    j = 1:dimensionSize;
    
    % Calculates output using array based operations
    resultMatrix = 1 ./ (i + j - 1);
end

% PART C
% Sets test dimensions and allocates space for timing data
dimensionArray = 1000:1000:10000;
loopExecutionTimes = zeros(size(dimensionArray));
vectorExecutionTimes = zeros(size(dimensionArray));

% Measures the speed code runs at for methods at each scale using tic/toc
for index = 1:length(dimensionArray)
    dimensionSize = dimensionArray(index);
    
    % Records time for non vectorized
    tic;
    mult_for(dimensionSize);
    loopExecutionTimes(index) = toc;
    
    % Record time for vectorized
    tic;
    mult_vec(dimensionSize);
    vectorExecutionTimes(index) = toc;
end

% Generates graph comparing efficiency of calculations
figure;
plot(dimensionArray, loopExecutionTimes, '-', 'LineWidth', 3); hold on;
plot(dimensionArray, vectorExecutionTimes, '--', 'LineWidth', 3);
grid on;
xlabel('n');
ylabel('Time (seconds)');
title('Performance Comparison: for-loop vs. vectorization');
legend('mult\_for', 'mult\_vec');