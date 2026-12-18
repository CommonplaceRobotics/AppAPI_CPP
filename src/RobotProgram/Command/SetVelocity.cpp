#include "SetVelocity.h"

namespace App
{
namespace RobotProgram
{
namespace Command
{

/**
 * @brief Constructor
 * @param axisIndex external axis index (0..2)
 * @param velocity target velocity in user-defined units
 * @param accelerationPercent acceleration in percent of the maximum acceleration (currently not used)
 */
SetVelocity::SetVelocity(int axisIndex, float velocity, float accelerationPercent)
{
    if (axisIndex < 0 || axisIndex >= 3) throw std::invalid_argument("invalid axis index");
    if (accelerationPercent < 0 || accelerationPercent > 100) throw std::invalid_argument("invalid acceleration value");

    data.set_jointnum(axisIndex);
    data.set_velocity(velocity);
    data.set_acceleration(accelerationPercent);
}

/**
 * @brief Gets the command parameters for AddCommandRequest
 */
robotcontrolapp::AddCommandRequest_CmdParameters SetVelocity::GetCmdParameters() const
{
    robotcontrolapp::AddCommandRequest_CmdParameters ret;
    *ret.mutable_set_velocity() = data;
    return ret;
}

/**
 * @brief Gets the external axis index
 * @return external axis index (0..2)
 */
int SetVelocity::GetAxis() const
{
    return data.jointnum();
}

/**
 * @brief Gets the target velocity
 * @return velocity in user-defined units
 */
float SetVelocity::GetVel() const
{
    return data.velocity();
}

/**
 * @brief Gets the acceleration
 * @return acceleration in percent of maximum acceleration (0..100)
 */
float SetVelocity::GetAcceleration() const
{
    return data.acceleration();
}

/**
 * @brief Sets the external axis index
 * @param axis external axis index (0..2)
 */
void SetVelocity::SetAxis(int axis)
{
    if (axis < 0 || axis >= 3) throw std::invalid_argument("invalid axis index");
    data.set_jointnum(axis);
}

/**
 * @brief Sets the target velocity
 * @param velocity velocity in user-defined units
 */
void SetVelocity::SetVel(float velocity)
{
    data.set_velocity(velocity);
}

/**
 * @brief Sets the acceleration
 * @param accelerationPercent acceleration in percent of maximum acceleration (0..100)
 */
void SetVelocity::SetAcceleration(float accelerationPercent) 
{
    if (accelerationPercent < 0 || accelerationPercent > 100) throw std::invalid_argument("invalid acceleration value");
    data.set_acceleration(accelerationPercent);
}

} // namespace Command
} // namespace RobotProgram
} // namespace App
