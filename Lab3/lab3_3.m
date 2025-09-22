clear; clc; close all; % Clean workspace

% Serial communication setup
s = serialport("COM3", 57600);
configureTerminator(s, "CR/LF");

numTests = 10;
data = zeros(numTests, 2); % Initialize storage for frequency & attenuation

% Data acquisition loop
for k = 1:numTests

    while s.NumBytesAvailable == 0
        pause(0.1); % Wait for data
    end

    tokens = strsplit(strtrim(readline(s)), ","); % Read & split serial data

    if numel(tokens) >= 2
        data(k, :) = str2double(tokens); % Store frequency & attenuation
    end

end

clear s; % Close serial connection

% Process measured data
freq_meas = data(:, 1); % Extract frequency values
atten_meas = data(:, 2); % Extract attenuation values

% Compute theoretical attenuation using RC low-pass filter model
freq_ideal = logspace(log10(min(freq_meas)), log10(max(freq_meas)), 200);
G = 1 ./ (1 +5e-3 * 2 * pi .* freq_ideal * 1i);
atten_ideal = 20 * log10(abs(G));

% Plot measured vs. theoretical attenuation
figure;
semilogx(freq_meas, atten_meas, "o-", "MarkerFaceColor", "b", "LineWidth", 1.5);
hold on;
semilogx(freq_ideal, atten_ideal, "LineWidth", 2);
grid on;
xlabel("Frequency (Hz)"); ylabel("Attenuation (dB)");
title(sprintf("Filter Corner Frequency: %.2f", 1/5e-3/2 / pi));
legend("Measured Attenuation", "Theoretical Attenuation");
