#pragma once
#include <sstream>
#include <iomanip>

class FPSCounter
{
public:
	FPSCounter()
	{
		m_avgcount = 0;
		m_totalelpasedtime = 0;
		m_fps = 0.0f;
		m_oldticks = 0;
	}

	float update(unsigned int ticks)
	{
		unsigned int elapsedtime = ticks - m_oldticks;
		m_oldticks = ticks;
		m_totalelpasedtime += elapsedtime;
		m_avgcount++;
		return static_cast<float>(elapsedtime) / 1000.0f;
	}

	float GetFPS()
	{
		if (m_totalelpasedtime > 250)	//change fps after 1/4 sec
		{
			unsigned int avgelapsedtime = m_totalelpasedtime / m_avgcount;
			m_fps = 1000.0f / avgelapsedtime;
			m_totalelpasedtime = 0;
			m_avgcount = 0;
		}
		return m_fps;
	}

	std::string GetFPSStr()
	{
		std::stringstream ss;
		ss << std::fixed << std::setprecision(1) << "FPS: " << GetFPS();
		return ss.str();
	}

private:
	unsigned int m_oldticks;
	unsigned int m_avgcount;
	unsigned int m_totalelpasedtime;
	float m_fps;
};