/*
 * Logger.cpp - implementation of a fully-independent, generic logger.
 * The logger first scans the system and prepare individual loggers
 * per detected device, then starts periodic query of the per-device data.
 */

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <string>
#include <map>

#include "api.h"
#include "pros/apix.h"


class LogStream {
    char m_buffer[65536];
    int m_pos;
    bool m_ready;
    std::string m_fname;
    FILE* m_file;

    static void dumpError(const char* text, int rc, int rr) {
        printf("Error %s: rc=%d, err=%d/%s\n", text, rc, rr, strerror(rr));
        fflush(stdout);
    }

public:
    LogStream(std::string basename) : m_buffer(), m_pos(0), m_ready(false), m_fname(basename), m_file(nullptr) {}
    ~LogStream() { if (m_file) fclose(m_file); }

    bool setup();
    void flush();
    void write(const char *fmt, ...);
};


/**
 * Find the counter file for given context, try to read the value and set up
 * the actual file name to use.
 */
bool LogStream::setup() {
    int count = 0;
    int rc;

    // No SD, no logging
    if (!pros::usd::is_installed()) {
        printf("No SD card found, skipping logger\n");
        return false;
    }

    std::string idxName = std::string("/usd/") + m_fname + ".idx";
    FILE* idxFile = fopen(idxName.c_str(), "r");

    if (idxFile) {
        rc = fscanf(idxFile, "%d", &count);
        if (rc != 1 || count <= 0) { // failed interpreting the counter
            printf("Can't read index file '%s', starting from 1\n", idxName.c_str());
        }
        fclose (idxFile);
    } else {
        dumpError("No idfFile", 0, errno);
    }

    // increment and save new counter
    count++;
    idxFile = fopen(idxName.c_str(), "w");
    if (!idxFile) {
        printf("Can't create index file '%s', giving up\n", idxName.c_str());
        return false;
    } else {
        rc = fprintf(idxFile, "%d", count);
        int rr = errno;
        fflush (idxFile);
        fclose (idxFile);
        if (rc <= 0) { // failed interpreting the counter
            dumpError("Saving counter", rc, rr);
             return false;
        }
    }

    // prepare the data file name
    char buf[128];
    snprintf(buf, sizeof(buf), "/usd/%s%04d.csv", m_fname.c_str(), count);
    m_fname = std::string(buf);

    // now try creating it
    m_file = fopen(m_fname.c_str(), "w");
    if (!m_file) {
        printf("Can't create data file '%s', giving up\n", m_fname.c_str());
        return false;
    } else {
        printf("SD card logging into %s\n", m_fname.c_str());
        m_ready = true;
        return true;
    }
}

void LogStream::flush() {
    if (m_file) {
        // dump the buffer
        int count = fwrite(m_buffer, 1, m_pos, m_file);
        if (count != m_pos) {
            dumpError("Write, abort logging", count, errno);
            fclose (m_file);
            m_file = nullptr;
            m_ready = false;
            return;
        }

        m_pos = 0;

        // close and reopen to force pros/VexOs to update file size
        fflush(m_file);
        fclose (m_file);
        m_file = fopen(m_fname.c_str(), "a");
        if (!m_file) {
            dumpError("Reopening, abort logging", 0, errno);
            m_ready = false;
            return;
        }
    }

}

/** Append formatted text to the buffer, flushing as necessary */
void LogStream::write(const char *fmt, ...) {
    va_list ap;

    if (!m_ready) return;
    int space = sizeof(m_buffer) - m_pos;

    va_start(ap, fmt);
    int size = vsnprintf(m_buffer + m_pos, space, fmt, ap);
    va_end(ap);

    if (size < 0) {
        // formatting error
        m_ready = false;
        return;
    }

    if (size < space) {
        // written into the buffer, bump the pointer
        m_pos += size;
        return;
    }

    // Likely not enough space, flush first
    flush();
    if (m_ready) return;

    space = sizeof(m_buffer) - m_pos; // m_pos should be 0 now

    va_start(ap, fmt);
    size = vsnprintf(m_buffer + m_pos, space, fmt, ap);
    va_end(ap);

    if (size >= space || size < 0) { // formatting error or still not enough space
        m_ready = false;
    } else {
        m_pos += size; // written into the buffer, bump the pointer
    }
}




//--------------------------------------------------------------------------

class Logger;

class LogTarget {
    Logger &m_parent;
    std::string m_prefix;

protected:
    static std::string formatName(char prefix, int port) {
        char buf[8];
        snprintf(buf, sizeof(buf), "%c%02d.", prefix, port);
        return buf;
    }

    void log(std::string key, float value);

public:
    LogTarget(Logger& parent, char prefix, int port)
        : m_parent(parent)
        , m_prefix(formatName(prefix, port))
    {}
    virtual ~LogTarget() = default;

    virtual void collectData() = 0;
};


class LogMotor : public LogTarget {
    // Can't use pros::Motor instance, since all CTORs modify the motor state
    int m_port;
    static bool isSmall(int port);
public:
    LogMotor(Logger& parent, int port)
        : LogTarget(parent, isSmall(port) ? 'm' : 'M', port)
        , m_port(port)
    {}

    virtual void collectData();
};

class LogImu : public LogTarget {
    pros::Imu m_dev;
public:
    LogImu(Logger& parent, int port)
        : LogTarget(parent, 'I', port)
        , m_dev(port)
    {}

    virtual void collectData();
};

/**
 * Rotation sensor supports measuring both absolute and relative angle,
 * as well as angular speed. Internally, it recognizes 4096 steps
 * per rotation, so the reports in centidegrees have uneven granularity
 * of 8-9 LSBs.
 * The rotation speed is only reported in integer degrees per second.
 */
class LogRotation : public LogTarget {
    pros::Rotation m_dev;
public:
    LogRotation(Logger& parent, int port)
        : LogTarget(parent, 'Q', port)
        , m_dev(port)
    {}

    virtual void collectData();
};

class LogDistance : public LogTarget {
    pros::Distance m_dev;
public:
    LogDistance(Logger& parent, int port)
        : LogTarget(parent, 'L', port)
        , m_dev(port)
    {}

    virtual void collectData();
};

class LogGps : public LogTarget {
    pros::Gps m_dev;
public:
    LogGps(Logger& parent, int port)
        : LogTarget(parent, 'G', port)
        , m_dev(port)
    {}

    virtual void collectData();
};

#define PORTS 22

class Logger {
    using devptr = std::shared_ptr<LogTarget>;

    LogStream m_log;
    std::map<std::string, float> m_map;
    uint32_t m_stamp;
    uint64_t m_lastFlush;

    devptr m_devs[PORTS];

    void collectDevices();
    void writeHeader();
    void writeData();
    void collectTick();
    void flush();

    void run();
    static void trampoline(void* arg) { ((Logger*)arg)->run(); }

public:
    Logger(std::string basename);
    ~Logger() = default;

    void put(std::string key, float value) { m_map[key] = value; }
};




//const char* filename = "/usd/log.log";
void Logger::run() {
    printf("Loggeer run loop\n");
    // delay startup so other static initializers could finish
    pros::delay(1000);

    if (!m_log.setup()) return;

    collectDevices();
    // perform the first collection to lock in the columns
    collectTick();
    writeHeader();

    uint64_t last =  pros::c::micros();
    while(true) {
        uint64_t now =  pros::c::micros();
        int64_t dt = last + 9500 - now;
        while (dt < 0) dt += 10000;
        int slp = dt/1000;

        // don't sleep for 0ms, that doesn't work
        if (slp > 0) pros::delay(slp);

        collectTick();
        writeData();
    }
}

Logger::Logger(std::string name)
        : m_log(name)
        , m_map()
        , m_devs()
        , m_stamp(0)
        , m_lastFlush(0)
{
    pros::c::task_create(trampoline, this, TASK_PRIORITY_DEFAULT, TASK_STACK_DEPTH_DEFAULT, "Logging Task");
}

/**
 * PROS doesn't sync until you close the file.
 * Close and repopen.
 */
void Logger::flush() {
    uint64_t now =  pros::c::micros();

    if (now - m_lastFlush > (3*1000*1000)) {
        m_lastFlush = now;
        m_log.flush();
    }
}

void Logger::collectDevices() {
    for (int i=0; i<PORTS; i++) {
        devptr& dm = m_devs[i];
        pros::c::v5_device_e_t type = pros::c::registry_get_plugged_type(i);
        if (type == 0) continue;

        printf("Found device type %d at port %d\n", (int)type, i+1);

        if (type == pros::c::E_DEVICE_MOTOR) {
            dm = std::make_shared<LogMotor>(*this, i+1);
        } else if (type == pros::c::E_DEVICE_ROTATION) {
            dm = std::make_shared<LogRotation>(*this, i+1);
        } else if (type == pros::c::E_DEVICE_DISTANCE) {
            dm = std::make_shared<LogDistance>(*this, i+1);
        } else if (type == pros::c::E_DEVICE_GPS) {
            dm = std::make_shared<LogGps>(*this, i+1);
        } else if (type == pros::c::E_DEVICE_IMU) {
            dm = std::make_shared<LogImu>(*this, i+1);
        }
    }
}

void Logger::collectTick() {
//    uint64_t start =  pros::c::micros();
    m_stamp = pros::c::millis();

    for (int i=0; i<PORTS; i++) {
        devptr& dm = m_devs[i];
        if (dm) dm->collectData();
    }

//    uint64_t stop =  pros::c::micros();
//    printf("Collect from %llu to %llu took %llu[us]\n", start, stop, (stop-start));
}

void Logger::writeHeader() {
    m_log.write("Sys.Time");

    for (auto it = m_map.begin(); it != m_map.end(); ++it) {
        m_log.write(",%s", it->first.c_str());
    }
    m_log.write(",\n");

    flush();
}

void Logger::writeData() {
//    uint64_t start =  pros::c::micros();

    m_log.write("%u", m_stamp);

    for (auto it = m_map.begin(); it != m_map.end(); ++it) {
        m_log.write(",%f", it->second);
    }
    m_log.write("\n");

//    uint64_t t2 =  pros::c::micros();
//
    flush();
//    uint64_t t3 =  pros::c::micros();

//    printf("Format took %llu[us], flush took %llu[us]\n", (t2-start), (t3-t2));
}


void LogTarget::log(std::string key, float value) {
    m_parent.put(m_prefix + key, value);
}


/**
 * Examine the type of the motor.
 * The 5.5W motor only supports 200RPM operation and will ignore set
 * attempts to configure any other cartridge.
 * We try this configurationtemporarily, evaluate the success,
 * then quickly reconfigure the motor back, so this operation opens
 * a short race condition window.
 */
bool LogMotor::isSmall(int port) {
    bool small = false;
    pros::motor_gearset_e_t saved = pros::c::motor_get_gearing(port);
    pros::c::motor_set_gearing(port, pros::E_MOTOR_GEAR_600);
    small = (pros::c::motor_get_gearing(port) == pros::E_MOTOR_GEAR_200);
    pros::c::motor_set_gearing(port, saved);

    return small;
}

void LogMotor::collectData() {
    log("amp", 0.001 * pros::c::motor_get_current_draw(m_port)); // [A] from [mA] reading
    log("vlt", 0.001 * pros::c::motor_get_voltage(m_port));      // [V] from [mV] reading
    log("pwr", pros::c::motor_get_power(m_port));                // [W]
    log("tmp", pros::c::motor_get_temperature(m_port));          // [°C]
    log("rpm", pros::c::motor_get_actual_velocity(m_port));      // [RPM]
    log("trq", pros::c::motor_get_torque(m_port));               // [Nm]

    log("pos", pros::c::motor_get_position(m_port));     // [selected units]
}

void LogImu::collectData() {
    pros::quaternion_s_t quat = m_dev.get_quaternion();
    pros::euler_s_t euler = m_dev.get_euler();
    pros::imu_gyro_s_t rates = m_dev.get_gyro_rate();
    pros::imu_accel_s_t accel = m_dev.get_accel();

    log("rot", m_dev.get_rotation());

    log("qx", quat.x);
    log("qy", quat.y);
    log("qz", quat.z);
    log("qw", quat.w);

    log("pitch", euler.pitch);
    log("roll", euler.roll);
    log("yaw", euler.yaw);

    log("w.x", rates.x);
    log("w.y", rates.y);
    log("w.z", rates.z);

    log("acc.x", accel.x);              // [G] X-axis acceleration in multiplies of 9.8m/s²
    log("acc.y", accel.y);              // [G] Y-axis acceleration in multiplies of 9.8m/s²
    log("acc.z", accel.z);              // [G] Z-axis acceleration in multiplies of 9.8m/s²
}

void LogGps::collectData() {
    pros::gps_gyro_s_t rates = m_dev.get_gyro_rate();
    pros::gps_accel_s_t accel = m_dev.get_accel();
    pros::gps_position_s_t pod = m_dev.get_position();
    pros::gps_status_s_t status = m_dev.get_position_and_orientation();

    log("x", status.x);   // [m] X position relative to start
    log("y", status.y);   // [m] Y position relative to start

    log("pitch", status.pitch);    // [°] pitch relative to start pose
    log("roll", status.roll);      // [°] roll relative to start pose
    log("yaw", status.yaw);        // [°] yaw relative to start pose

    log("head", m_dev.get_heading());   // [°] heading [0,360]
//    log("rot", m_dev.get_rotation());   // [°] accumulated rotation

    log("w.x", rates.x);                // [°/s] X-axis angular rate
    log("w.y", rates.y);                // [°/s] Y-axis angular rate
    log("w.z", rates.z);                // [°/s] Z-axis angular rate

    log("acc.x", accel.x);              // [m/s²] X-axis acceleration
    log("acc.y", accel.y);              // [m/s²] Y-axis acceleration
    log("acc.z", accel.z);              // [m/s²] Z-axis acceleration
}

void LogRotation::collectData() {
    log("rot", 0.01 * m_dev.get_position());    // [°] from [°/100] reading
    log("vel", m_dev.get_velocity());           // [°/s] rotation velocity (integer only)
    log("ang", 0.01 * m_dev.get_angle());       // [°] absolute angle from [°/100] reading
}

void LogDistance::collectData() {
    log("dist", m_dev.get());
    log("vel", m_dev.get_object_velocity());
    log("size", m_dev.get_object_size());
    log("cnf", m_dev.get_confidence());
};

Logger lg("else");
