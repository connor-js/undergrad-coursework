% Q3 PART C: Performance comparison of sparse vs full storage
% Compares computation time for solving Poisson equation

% Sets test dimensions and allocates space for timing data
dimensionArray = 10:10:100;
sparseExecutionTimes = zeros(size(dimensionArray));
fullExecutionTimes = zeros(size(dimensionArray));

% Measures the speed code runs at for both methods at each scale
for index = 1:length(dimensionArray)
    n = dimensionArray(index);
    
    % Creates random vector b of appropriate size
    b = rand(n^2, 1);
    
    % Records time for sparse storage
    tic;
    x_sparse = sparsePoissonSolve(b, n);
    sparseExecutionTimes(index) = toc;
    
    % Records time for full storage
    tic;
    x_full = fullPoissonSolve(b, n);
    fullExecutionTimes(index) = toc;
end

% Generates graph comparing efficiency of sparse vs full storage
figure;
plot(dimensionArray, sparseExecutionTimes, '-o', 'LineWidth', 2); hold on;
plot(dimensionArray, fullExecutionTimes, '-s', 'LineWidth', 2);
grid on;
xlabel('n');
ylabel('Time (seconds)');
title('Performance Comparison: Sparse vs Full Storage');
legend('Sparse Storage', 'Full Storage');

% Displays summary of results
fprintf('\n===== PERFORMANCE COMPARISON SUMMARY =====\n');
fprintf('Matrix dimensions tested: %d^2 x %d^2 to %d^2 x %d^2\n', ...
    dimensionArray(1), dimensionArray(1), dimensionArray(end), dimensionArray(end));
fprintf('\nFinal timing (n = %d):\n', dimensionArray(end));
fprintf('  Sparse storage: %.4f seconds\n', sparseExecutionTimes(end));
fprintf('  Full storage:   %.4f seconds\n', fullExecutionTimes(end));
fprintf('  Speedup factor: %.2fx\n', fullExecutionTimes(end) / sparseExecutionTimes(end));
fprintf('==========================================\n\n');
