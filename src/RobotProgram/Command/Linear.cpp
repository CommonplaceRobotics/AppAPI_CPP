#include "Linear.h"

namespace App
{
namespace RobotProgram
{
namespace Command
{

/**
 * @brief Default constructor
 */
Linear::Linear()
{
    data.set_type(robotcontrolapp::CmdLinearParameters_Type_Absolute);
    for (size_t i = 0; i < 3; i++) data.add_target_pos_ext_joints(0);
    SetVelocity(VELOCITY_DEFAULT);
    SetAcceleration(ACCELERATION_DEFAULT);
    SetSmoothing(SMOOTHING_DEFAULT);
    SetAbortCondition("false");
    SetReferenceFrame("#base");
}

/**
 * @brief Constructor
 * @param x X target position in mm
 * @param y Y target position in mm
 * @param z Z target position in mm
 * @param a A target orientation in degrees
 * @param b B target orientation in degrees
 * @param c C target orientation in degrees
 * @param e1 E1 target position in user-defined units
 * @param e2 E2 target position in user-defined units
 * @param e3 E3 target position in user-defined units
 * @param velocity velocity in mm/s
 * @param acceleration acceleration in percent (0..100)
 * @param smoothing smoothing in percent (0..100)
 * @param abortCondition abort condition, if true the motion is aborted and the next command is started
 */
Linear::Linear(float x, float y, float z, float a, float b, float c, float e1, float e2, float e3, float velocity, float acceleration, float smoothing,
               const std::string& abortCondition)
{
    data.set_target_x(x);
    data.set_target_y(y);
    data.set_target_z(z);
    data.set_target_a(a);
    data.set_target_b(b);
    data.set_target_c(c);
    data.add_target_pos_ext_joints(e1);
    data.add_target_pos_ext_joints(e2);
    data.add_target_pos_ext_joints(e3);

    SetVelocity(velocity);
    SetAcceleration(acceleration);
    SetSmoothing(smoothing);
    SetAbortCondition(abortCondition);
    SetReferenceFrame("#base");
}

/**
 * @brief Constructor
 * @param motionType motion type
 * @param variableName variable name, the target position is read from this position variable
 * @param velocity velocity in mm/s
 * @param acceleration acceleration in percent (0..100)
 * @param smoothing smoothing in percent (0..100)
 * @param abortCondition abort condition, if true the motion is aborted and the next command is started
 */
Linear::Linear(const std::string& variableName, float velocity, float acceleration, float smoothing, const std::string& abortCondition)
{
    for (size_t i = 0; i < 3; i++) data.add_target_pos_ext_joints(0);
    data.set_target_pos_variable(variableName);
    SetVelocity(velocity);
    SetAcceleration(acceleration);
    SetSmoothing(smoothing);
    SetAbortCondition(abortCondition);
    SetReferenceFrame("#base");
}

/**
 * @brief Default constructor
 */
LinearRelativeBase::LinearRelativeBase()
{
    data.set_type(robotcontrolapp::CmdLinearParameters_Type_RelativeBase);
}

/**
 * @brief Constructor
 * @param x X target position in mm
 * @param y Y target position in mm
 * @param z Z target position in mm
 * @param a A target orientation in degrees
 * @param b B target orientation in degrees
 * @param c C target orientation in degrees
 * @param e1 E1 target position in user-defined units
 * @param e2 E2 target position in user-defined units
 * @param e3 E3 target position in user-defined units
 * @param velocity velocity in mm/s
 * @param acceleration acceleration in percent (0..100)
 * @param smoothing smoothing in percent (0..100)
 * @param abortCondition abort condition, if true the motion is aborted and the next command is started
 */
LinearRelativeBase::LinearRelativeBase(float x, float y, float z, float a, float b, float c, float e1, float e2, float e3, float velocity, float acceleration,
                                       float smoothing, const std::string& abortCondition)
    : Linear(x, y, z, a, b, c, e1, e2, e3, velocity, acceleration, smoothing, abortCondition)
{
    data.set_type(robotcontrolapp::CmdLinearParameters_Type_RelativeBase);
}

/**
 * @brief Constructor
 * @param variableName variable name, the target position is read from this position variable
 * @param velocity velocity in mm/s
 * @param acceleration acceleration in percent (0..100)
 * @param smoothing smoothing in percent (0..100)
 * @param abortCondition abort condition, if true the motion is aborted and the next command is started
 */
LinearRelativeBase::LinearRelativeBase(const std::string& variableName, float velocity, float acceleration, float smoothing, const std::string& abortCondition)
    : Linear(variableName, velocity, acceleration, smoothing, abortCondition)
{
    data.set_type(robotcontrolapp::CmdLinearParameters_Type_RelativeBase);
}

/**
 * @brief Default constructor
 */
LinearRelativeTool::LinearRelativeTool()
{
    data.set_type(robotcontrolapp::CmdLinearParameters_Type_RelativeTool);
}

/**
 * @brief Constructor
 * @param x X target position in mm
 * @param y Y target position in mm
 * @param z Z target position in mm
 * @param a A target orientation in degrees
 * @param b B target orientation in degrees
 * @param c C target orientation in degrees
 * @param e1 E1 target position in user-defined units
 * @param e2 E2 target position in user-defined units
 * @param e3 E3 target position in user-defined units
 * @param velocity velocity in mm/s
 * @param acceleration acceleration in percent (0..100)
 * @param smoothing smoothing in percent (0..100)
 * @param abortCondition abort condition, if true the motion is aborted and the next command is started
 */
LinearRelativeTool::LinearRelativeTool(float x, float y, float z, float a, float b, float c, float e1, float e2, float e3, float velocity, float acceleration,
                                       float smoothing, const std::string& abortCondition)
    : Linear(x, y, z, a, b, c, e1, e2, e3, velocity, acceleration, smoothing, abortCondition)
{
    data.set_type(robotcontrolapp::CmdLinearParameters_Type_RelativeTool);
}

/**
 * @brief Constructor
 * @param variableName variable name, the target position is read from this position variable
 * @param velocity velocity in mm/s
 * @param acceleration acceleration in percent (0..100)
 * @param smoothing smoothing in percent (0..100)
 * @param abortCondition abort condition, if true the motion is aborted and the next command is started
 */
LinearRelativeTool::LinearRelativeTool(const std::string& variableName, float velocity, float acceleration, float smoothing, const std::string& abortCondition)
    : Linear(variableName, velocity, acceleration, smoothing, abortCondition)
{
    data.set_type(robotcontrolapp::CmdLinearParameters_Type_RelativeTool);
}

/**
 * @brief Gets the command parameters for AddCommandRequest
 */
robotcontrolapp::AddCommandRequest_CmdParameters Linear::GetCmdParameters() const
{
    robotcontrolapp::AddCommandRequest_CmdParameters ret;
    *ret.mutable_linear() = data;
    return ret;
}

/**
 * @brief Returns true if the position is read from a variable
 * @return
 */
bool Linear::IsPositionFromVariable() const
{
    return data.has_target_pos_variable();
}

/**
 * @brief Returns true if the constant position values are used
 * @return
 */
bool Linear::IsPositionConstant() const
{
    return !data.has_target_pos_variable();
}

/**
 * @brief Gets the position variable name
 * @return name of the position variable
 */
std::string Linear::GetVariable() const
{
    if (data.has_target_pos_variable())
        return data.target_pos_variable();
    else
        return "";
}

/**
 * @brief Sets the position variable name
 * @param variable name of the position variable
 */
void Linear::SetVariable(const std::string& variable)
{
    data.set_target_pos_variable(variable);
}

/**
 * @brief Gets the target X position
 * @return position in mm
 */
float Linear::GetX() const
{
    return data.target_x();
}

/**
 * @brief Gets the target Y position
 * @return position in mm
 */
float Linear::GetY() const
{
    return data.target_y();
}

/**
 * @brief Gets the target Z position
 * @return position in mm
 */
float Linear::GetZ() const
{
    return data.target_z();
}

/**
 * @brief Gets the target A orientation
 * @return position in degrees
 */
float Linear::GetA() const
{
    return data.target_a();
}

/**
 * @brief Gets the target B orientation
 * @return position in degrees
 */
float Linear::GetB() const
{
    return data.target_b();
}

/**
 * @brief Gets the target C orientation
 * @return position in degrees
 */
float Linear::GetC() const
{
    return data.target_c();
}

/**
 * @brief Sets the target X position
 * @param x position in mm
 */
void Linear::SetX(float x)
{
    data.set_target_x(x);
    data.clear_target_pos_variable();
}

/**
 * @brief Sets the target Y position
 * @param y position in mm
 */
void Linear::SetY(float y)
{
    data.set_target_y(y);
    data.clear_target_pos_variable();
}

/**
 * @brief Sets the target Z position
 * @param z position in mm
 */
void Linear::SetZ(float z)
{
    data.set_target_z(z);
    data.clear_target_pos_variable();
}

/**
 * @brief Sets the target A orientation
 * @param a orientation in degrees
 */
void Linear::SetA(float a)
{
    data.set_target_a(a);
    data.clear_target_pos_variable();
}

/**
 * @brief Sets the target B orientation
 * @param b orientation in degrees
 */
void Linear::SetB(float b)
{
    data.set_target_b(b);
    data.clear_target_pos_variable();
}

/**
 * @brief Sets the target C orientation
 * @param c orientation in degrees
 */
void Linear::SetC(float c)
{
    data.set_target_c(c);
    data.clear_target_pos_variable();
}

/**
 * @brief Gets the target position for E1
 * @return position in user-defined units
 */
float Linear::GetE1() const
{
    return data.target_pos_ext_joints(0);
}

/**
 * @brief Gets the target position for E2
 * @return position in user-defined units
 */
float Linear::GetE2() const
{
    return data.target_pos_ext_joints(1);
}

/**
 * @brief Gets the target position for E3
 * @return position in user-defined units
 */
float Linear::GetE3() const
{
    return data.target_pos_ext_joints(2);
}

/**
 * @brief Sets the target position for E1
 * @param pos position in user-defined units
 */
void Linear::SetE1(float pos)
{
    data.set_target_pos_ext_joints(0, pos);
    data.clear_target_pos_variable();
}

/**
 * @brief Sets the target position for E2
 * @param pos position in user-defined units
 */
void Linear::SetE2(float pos)
{
    data.set_target_pos_ext_joints(1, pos);
    data.clear_target_pos_variable();
}

/**
 * @brief Sets the target position for E3
 * @param pos position in user-defined units
 */
void Linear::SetE3(float pos)
{
    data.set_target_pos_ext_joints(2, pos);
    data.clear_target_pos_variable();
}

/**
 * @brief Gets the velocity in percent (0..100)
 * @return
 */
float Linear::GetVelocity() const
{
    return data.velocity_mms();
}

/**
 * @brief Gets the acceleration in percent (0..100)
 * @return
 */
float Linear::GetAcceleration() const
{
    return data.acceleration_percent();
}

/**
 * @brief Gets the smoothing in percent (0..100)
 * @return
 */
float Linear::GetSmoothing() const
{
    return data.smoothing_percent();
}

/**
 * @brief Sets the velocity in percent (0..100)
 * @param vel
 */
void Linear::SetVelocity(float vel)
{
    data.set_velocity_mms(vel);
}

/**
 * @brief Sets the acceleration in percent (0..100)
 * @param acc
 */
void Linear::SetAcceleration(float acc)
{
    data.set_acceleration_percent(acc);
}

/**
 * @brief Sets the smoothing in percent (0..100)
 * @param smooth
 */
void Linear::SetSmoothing(float smooth)
{
    data.set_smoothing_percent(smooth);
}

/**
 * @brief Gets the abort condition
 * @return
 */
std::string Linear::GetAbortCondition()
{
    return data.abort_condition();
}

/**
 * @brief Sets the abort condition
 * @param condition abort condition, if true the motion is aborted
 */
void Linear::SetAbortCondition(const std::string& condition)
{
    data.set_abort_condition(condition);
}

/**
 * @brief Gets the reference frame
 * @return Reference frame name
 */
std::string Linear::GetReferenceFrame() const
{
    if (data.has_reference_frame())
        return data.reference_frame();
    else
        return "#base";
}

/**
 * @brief Sets the reference frame
 * @param frame Reference frame name
 */
void Linear::SetReferenceFrame(const std::string& frame)
{
    data.set_reference_frame(frame);
}

} // namespace Command
} // namespace RobotProgram
} // namespace App
