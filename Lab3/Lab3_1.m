clear; clc; close all; % Clean workspace

com_port = "COM3";
baud_rate = 57600;
R = 1000; C = 1e-6; % RC filter values

s = serialport(com_port, baud_rate);
configureTerminator(s, "CR/LF");

frequency = str2double(strtrim(readline(s))); % Read frequency
pause(10 / frequency); flush(s); % Wait for data stabilization

measurment_time = 2; data = []; % Measurement duration & storage

t_start = tic;

while toc(t_start) < measurment_time

    if s.NumBytesAvailable > 0
        tokens = split(strtrim(readline(s)), ","); % Read and parse data

        if numel(tokens) == 2
            data = [data; str2double(tokens{1}), str2double(tokens{2})]; %#ok<AGROW>
        end

    end

end

clear s; % Close serial connection

time_vector = data(:, 1) ./ 1000; % Convert time to seconds
filtered_voltage = data(:, 2);

G = 1 / (1 + R * C * 2 * pi * frequency * 1i); % Compute filter response
M = abs(G); ph = phase(G);

input_voltage = 2.5 * sin(2 * pi * frequency .* time_vector) + 2.5;
ideal_voltage = 2.5 .* M .* sin(2 .* pi .* frequency .* time_vector + ph) + 2.5;

figure;
plot(time_vector, input_voltage); hold on;
plot(time_vector, ideal_voltage, "LineWidth", 1.5);
plot(time_vector, filtered_voltage, "LineWidth", 1.5);

xlabel("Time (s)"); ylabel("Voltage (V)"); title("Frequency (Hz)", frequency);
legend("Input Voltage", "Desired Sine Voltage", "Filtered Voltage");
grid on;
