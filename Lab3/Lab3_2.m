clear; clc; close all; % Clean workspace and close figures

% Serial communication setup
com_port = "COM3";
baud_range = 57600;
s = serialport(com_port, baud_range);
configureTerminator(s, "CR/LF");
pause(2); flush(s); % Pause and clear buffer

% Measurement initialization
start_time = tic;
data = [];
total_time = 0.5; % Data collection duration

% RC filter parameters
% R = 10e3; % Resistance (Ohms)
R = 5e3; % Alternate resistance
C = 1e-6; % Capacitance (Farads)

% Frequency setup
low_frequency = 4;
high_frequency = 4 * 10 ^ 1.146; % Higher frequency component

% Data acquisition loop
while toc(start_time) < total_time
    if s.NumBytesAvailable > 0
        tokens = split(strtrim(readline(s)), ","); % Read & parse incoming data
        if numel(tokens) == 2
            data = [data; str2double(tokens{1}), str2double(tokens{2})]; %#ok<AGROW>
        end
    end
end

clear s; % Close serial connection

% Time and voltage extraction
time = data(:, 1) ./ 1000; % Convert time to seconds
filtered = data(:, 2); % Measured filtered signal

% Generate original PWM signal (sum of two sine waves)
origin = 1.25 * (sin(2 * pi * low_frequency .* time) + sin(2 * pi * high_frequency .* time)) + 2.5;

% Compute RC filter response at low and high frequencies
G_low = 1 / (1 + R * C * 2 * pi * low_frequency * 1i);
M_low = abs(G_low); ph_low = phase(G_low);

G_high = 1 / (1 + R * C * 2 * pi * high_frequency * 1i);
M_high = abs(G_high); ph_high = phase(G_high);

% Generate ideal filtered response
ideal = 1.25 * (M_low * sin(2 * pi * low_frequency .* time + ph_low) + M_high * sin(2 * pi * high_frequency .* time + ph_high)) + 2.5;

% Plot signals
figure;
hold on;
plot(time, origin, "LineWidth", 1.5); % Original PWM input
plot(time, ideal, "LineWidth", 1.5); % Ideal filtered response
plot(time, filtered, "LineWidth", 1.5); % Measured output

xlabel("Time (s)"); ylabel("Voltage (V)");
title(sprintf("Filter Corner Frequency: %.2f Hz", 1 / R / C / 2 / pi));
legend("Origin PWM", "Ideal filtered response", "Measured output");
grid on;
