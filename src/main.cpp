#include <Arduino.h>
#include <math.h>
#include "sampling.h"

constexpr unsigned sampleCount = 1024;
constexpr uint32_t periodUs = 1000;
uint16_t samples[sampleCount];
uint32_t block;

void setup() {
    Serial.begin(115200);
    analogReadResolution(12);
    Serial.println("block,valid,count,mean_lsb,rms_lsb,min_lsb,max_lsb,rail_hits,period_us");
}

void loop() {
    uint32_t deadline = micros() + periodUs;
    float mean = 0;
    float squaredDeviation = 0;
    unsigned railHits = 0;
    unsigned low = 4095;
    unsigned high = 0;
    bool valid = true;
    for (unsigned index = 0; index < sampleCount; ++index) {
        if (!waitForSample(deadline, periodUs)) valid = false;
        samples[index] = analogRead(A0);
    }
    for (unsigned index = 0; index < sampleCount; ++index) {
        unsigned sample = samples[index];
        float difference = sample - mean;
        mean += difference / (index + 1);
        squaredDeviation += difference * (sample - mean);
        if (sample < low) low = sample;
        if (sample > high) high = sample;
        if (sample == 0 || sample == 4095) ++railHits;
    }

    Serial.print(++block);
    Serial.print(','); Serial.print(valid);
    Serial.print(','); Serial.print(sampleCount);
    Serial.print(','); Serial.print(mean, 4);
    Serial.print(','); Serial.print(sqrtf(squaredDeviation / sampleCount), 4);
    Serial.print(','); Serial.print(low);
    Serial.print(','); Serial.print(high);
    Serial.print(','); Serial.print(railHits);
    Serial.print(','); Serial.println(periodUs);
    if (Serial.available() && Serial.read() == 'r') {
        for (unsigned index = 0; index < sampleCount; ++index) {
            Serial.print("# raw,");
            Serial.print(block);
            Serial.print(',');
            Serial.print(index);
            Serial.print(',');
            Serial.println(samples[index]);
        }
    }
}

