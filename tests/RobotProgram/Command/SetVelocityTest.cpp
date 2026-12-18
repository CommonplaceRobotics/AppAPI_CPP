#include <RobotProgram/Command/SetVelocity.h>
#include <gtest/gtest.h>

TEST(App_Command_SetVelocity, ConstructorDefault)
{
    App::RobotProgram::Command::SetVelocity cmd;
    EXPECT_EQ(0, cmd.GetAxis());
    EXPECT_EQ(0, cmd.GetVel());
    EXPECT_EQ(0, cmd.GetAcceleration());
    ASSERT_TRUE(cmd.GetCmdParameters().has_set_velocity());
    EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().jointnum());
    EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().velocity());
    EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().acceleration());
}

TEST(App_Command_SetVelocity, ConstructorIntFloatFloat)
{
    {
        const float jointIndex = 0;
        const float velocity = 0;
        const float acceleration = 0;

        App::RobotProgram::Command::SetVelocity cmd(jointIndex, velocity, acceleration);
        EXPECT_EQ(jointIndex, cmd.GetAxis());
        EXPECT_EQ(velocity, cmd.GetVel());
        EXPECT_EQ(acceleration, cmd.GetAcceleration());
        ASSERT_TRUE(cmd.GetCmdParameters().has_set_velocity());
        EXPECT_EQ(jointIndex, cmd.GetCmdParameters().set_velocity().jointnum());
        EXPECT_EQ(velocity, cmd.GetCmdParameters().set_velocity().velocity());
        EXPECT_EQ(acceleration, cmd.GetCmdParameters().set_velocity().acceleration());
    }

    {
        const float jointIndex = 1;
        const float velocity = 100;
        const float acceleration = 10;

        App::RobotProgram::Command::SetVelocity cmd(jointIndex, velocity, acceleration);
        EXPECT_EQ(jointIndex, cmd.GetAxis());
        EXPECT_EQ(velocity, cmd.GetVel());
        EXPECT_EQ(acceleration, cmd.GetAcceleration());
        ASSERT_TRUE(cmd.GetCmdParameters().has_set_velocity());
        EXPECT_EQ(jointIndex, cmd.GetCmdParameters().set_velocity().jointnum());
        EXPECT_EQ(velocity, cmd.GetCmdParameters().set_velocity().velocity());
        EXPECT_EQ(acceleration, cmd.GetCmdParameters().set_velocity().acceleration());
    }

    {
        const float jointIndex = 2;
        const float velocity = -100;
        const float acceleration = 10;

        App::RobotProgram::Command::SetVelocity cmd(jointIndex, velocity, acceleration);
        EXPECT_EQ(jointIndex, cmd.GetAxis());
        EXPECT_EQ(velocity, cmd.GetVel());
        EXPECT_EQ(acceleration, cmd.GetAcceleration());
        ASSERT_TRUE(cmd.GetCmdParameters().has_set_velocity());
        EXPECT_EQ(jointIndex, cmd.GetCmdParameters().set_velocity().jointnum());
        EXPECT_EQ(velocity, cmd.GetCmdParameters().set_velocity().velocity());
        EXPECT_EQ(acceleration, cmd.GetCmdParameters().set_velocity().acceleration());
    }

    // invalid axis
    {
        const float jointIndex = 3;
        const float velocity = 100;
        const float acceleration = 10;

        try
        {
            App::RobotProgram::Command::SetVelocity cmd(jointIndex, velocity, acceleration);
            FAIL();
        }
        catch (std::invalid_argument&)
        {}
    }

    // invalid axis
    {
        const float jointIndex = -1;
        const float velocity = 100;
        const float acceleration = 10;

        try
        {
            App::RobotProgram::Command::SetVelocity cmd(jointIndex, velocity, acceleration);
            FAIL();
        }
        catch (std::invalid_argument&)
        {}
    }

    // invalid axis
    {
        const float jointIndex = 3;
        const float velocity = 100;
        const float acceleration = 10;

        try
        {
            App::RobotProgram::Command::SetVelocity cmd(jointIndex, velocity, acceleration);
            FAIL();
        }
        catch (std::invalid_argument&)
        {}
    }

    // invalid acceleration
    {
        const float jointIndex = 1;
        const float velocity = 100;
        const float acceleration = -1;

        try
        {
            App::RobotProgram::Command::SetVelocity cmd(jointIndex, velocity, acceleration);
            FAIL();
        }
        catch (std::invalid_argument&)
        {}
    }

    // invalid acceleration
    {
        const float jointIndex = 1;
        const float velocity = 100;
        const float acceleration = 101;

        try
        {
            App::RobotProgram::Command::SetVelocity cmd(jointIndex, velocity, acceleration);
            FAIL();
        }
        catch (std::invalid_argument&)
        {}
    }
}

TEST(App_Command_SetVelocity, SetAxis)
{
    {
        App::RobotProgram::Command::SetVelocity cmd;

        const int axisIndex = 0;
        cmd.SetAxis(1);
        cmd.SetAxis(axisIndex);

        EXPECT_EQ(axisIndex, cmd.GetAxis());
        EXPECT_EQ(0, cmd.GetVel());
        EXPECT_EQ(0, cmd.GetAcceleration());
        ASSERT_TRUE(cmd.GetCmdParameters().has_set_velocity());
        EXPECT_EQ(axisIndex, cmd.GetCmdParameters().set_velocity().jointnum());
        EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().velocity());
        EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().acceleration());
    }

    {
        App::RobotProgram::Command::SetVelocity cmd;

        const int axisIndex = 1;
        cmd.SetAxis(axisIndex);

        EXPECT_EQ(axisIndex, cmd.GetAxis());
        EXPECT_EQ(0, cmd.GetVel());
        EXPECT_EQ(0, cmd.GetAcceleration());
        ASSERT_TRUE(cmd.GetCmdParameters().has_set_velocity());
        EXPECT_EQ(axisIndex, cmd.GetCmdParameters().set_velocity().jointnum());
        EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().velocity());
        EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().acceleration());
    }

    {
        App::RobotProgram::Command::SetVelocity cmd;

        const int axisIndex = 2;
        cmd.SetAxis(axisIndex);

        EXPECT_EQ(axisIndex, cmd.GetAxis());
        EXPECT_EQ(0, cmd.GetVel());
        EXPECT_EQ(0, cmd.GetAcceleration());
        ASSERT_TRUE(cmd.GetCmdParameters().has_set_velocity());
        EXPECT_EQ(axisIndex, cmd.GetCmdParameters().set_velocity().jointnum());
        EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().velocity());
        EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().acceleration());
    }

    // invalid index
    {
        App::RobotProgram::Command::SetVelocity cmd;

        const int axisIndex = -1;
        try
        {
            cmd.SetAxis(axisIndex);
            FAIL();
        }
        catch (std::invalid_argument&)
        {}
    }

    // invalid index
    {
        App::RobotProgram::Command::SetVelocity cmd;

        const int axisIndex = 3;
        try
        {
            cmd.SetAxis(axisIndex);
            FAIL();
        }
        catch (std::invalid_argument&)
        {}
    }
}

TEST(App_Command_SetVelocity, SetVelocity)
{
    {
        App::RobotProgram::Command::SetVelocity cmd;

        const float velocity = 100;

        cmd.SetVel(velocity);
        EXPECT_EQ(0, cmd.GetAxis());
        EXPECT_EQ(velocity, cmd.GetVel());
        EXPECT_EQ(0, cmd.GetAcceleration());
        ASSERT_TRUE(cmd.GetCmdParameters().has_set_velocity());
        EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().jointnum());
        EXPECT_EQ(velocity, cmd.GetCmdParameters().set_velocity().velocity());
        EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().acceleration());
    }

    {
        App::RobotProgram::Command::SetVelocity cmd;

        const float velocity = -100;

        cmd.SetVel(velocity);
        EXPECT_EQ(0, cmd.GetAxis());
        EXPECT_EQ(velocity, cmd.GetVel());
        EXPECT_EQ(0, cmd.GetAcceleration());
        ASSERT_TRUE(cmd.GetCmdParameters().has_set_velocity());
        EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().jointnum());
        EXPECT_EQ(velocity, cmd.GetCmdParameters().set_velocity().velocity());
        EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().acceleration());
    }
}

TEST(App_Command_SetVelocity, SetAcceleration)
{
    {
        App::RobotProgram::Command::SetVelocity cmd;

        const float acceleration = 0;

        cmd.SetAcceleration(50);
        cmd.SetAcceleration(acceleration);
        EXPECT_EQ(0, cmd.GetAxis());
        EXPECT_EQ(0, cmd.GetVel());
        EXPECT_EQ(acceleration, cmd.GetAcceleration());
        ASSERT_TRUE(cmd.GetCmdParameters().has_set_velocity());
        EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().jointnum());
        EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().velocity());
        EXPECT_EQ(acceleration, cmd.GetCmdParameters().set_velocity().acceleration());
    }

    {
        App::RobotProgram::Command::SetVelocity cmd;

        const float acceleration = 100;

        cmd.SetAcceleration(acceleration);
        EXPECT_EQ(0, cmd.GetAxis());
        EXPECT_EQ(0, cmd.GetVel());
        EXPECT_EQ(acceleration, cmd.GetAcceleration());
        ASSERT_TRUE(cmd.GetCmdParameters().has_set_velocity());
        EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().jointnum());
        EXPECT_EQ(0, cmd.GetCmdParameters().set_velocity().velocity());
        EXPECT_EQ(acceleration, cmd.GetCmdParameters().set_velocity().acceleration());
    }

    // invalid value
    {
        App::RobotProgram::Command::SetVelocity cmd;

        const float acceleration = -1;

        try
        {
            cmd.SetAcceleration(acceleration);
            FAIL();
        }
        catch (std::invalid_argument&)
        {}
    }

    // invalid value
    {
        App::RobotProgram::Command::SetVelocity cmd;

        const float acceleration = 101;

        try
        {
            cmd.SetAcceleration(acceleration);
            FAIL();
        }
        catch (std::invalid_argument&)
        {}
    }
}
