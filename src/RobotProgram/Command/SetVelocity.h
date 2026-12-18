#pragma once

#include <robotcontrolapp.grpc.pb.h>

#include "ICommand.h"

namespace App
{
namespace RobotProgram
{
namespace Command
{

/**
 * @brief Sets the velocity of external axes in velocity mode (e.g. conveyor)
 */
class SetVelocity : public ICommand
{
public:
    robotcontrolapp::CmdSetVelocityParameters data;

    /**
     * @brief Default constructor
     */
    SetVelocity() = default;

    /**
     * @brief Constructor
     * @param axisIndex external axis index (0..2)
     * @param velocity target velocity in user-defined units
     * @param accelerationPercent acceleration in percent of the maximum acceleration (currently not used)
     */
    SetVelocity(int axisIndex, float velocity, float accelerationPercent);

    /**
     * @brief Gets the command parameters for AddCommandRequest
     */
    virtual robotcontrolapp::AddCommandRequest_CmdParameters GetCmdParameters() const override;

    /**
     * @brief Gets the external axis index
     * @return external axis index (0..2)
     */
    int GetAxis() const;
    /**
     * @brief Gets the target velocity
     * @return velocity in user-defined units
     */
    float GetVel() const;
    /**
     * @brief Gets the acceleration
     * @return acceleration in percent of maximum acceleration (0..100)
     */
    float GetAcceleration() const;

    /**
     * @brief Sets the external axis index
     * @param axis external axis index (0..2)
     */
    void SetAxis(int axis);
    /**
     * @brief Sets the target velocity
     * @param velocity velocity in user-defined units
     */
    void SetVel(float velocity);
    /**
     * @brief Sets the acceleration
     * @param accelerationPercent acceleration in percent of maximum acceleration (0..100)
     */
    void SetAcceleration(float accelerationPercent);
};

} // namespace Command
} // namespace RobotProgram
} // namespace App
