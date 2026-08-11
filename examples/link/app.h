#pragma once

#include <entt/entt.hpp>

#include "core/U_core.h"

class LinkApp : public rigkit::IApp {
  public:
	LinkApp() {
		window().width = 640;
		window().height = 360;
		window().title = "rigAbletonLink - link";
	}
	void setup() override;
	void update(float dt) override;
	void draw() override;

  private:
	entt::entity m_pulse = entt::null;
	entt::entity m_orbiter = entt::null;
	float m_cx = 320.f;
	float m_cy = 180.f;
	float m_orbitR = 110.f;
	std::size_t m_lastPeers = static_cast<std::size_t>(-1);
	float m_logAccum = 0.f;
};
