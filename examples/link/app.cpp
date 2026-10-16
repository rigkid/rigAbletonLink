#include "app.h"

#include "core/RigKitEngine.h"
#include "core/pack/MPack.h"
#include "packs/rigAbletonLink/src/rigAbletonLink.h"
#include "packs/rigComponent/src/CTransform.h"
#include "packs/rigComponent/src/rig.h"
#include "packs/rigComponent/src/rigComponent.h"
#include "packs/rigMusicComponent/src/CMusicClock.h"
#include "packs/rigMusicComponent/src/CMusicTransport.h"
#include "packs/rigMusicComponent/src/rigMusicComponent.h"
#include "packs/rigSystems/src/rigSystems.h"

#include <cmath>
#include <spdlog/spdlog.h>

namespace {
constexpr float kTwoPi = 6.28318530718f;
} // namespace

void LinkApp::setup() {
	spdlog::info("link - Ableton Link -> CMusicClock / CMusicTransport");
	spdlog::info("link - run a second copy of this app to see peers and shared phase");
	m_engine->setClearColor(0.08f, 0.09f, 0.11f, 1.0f);

	auto* packs = m_engine->getPackManager();
	if (!packs) {
		return;
	}
	packs->registerPack(std::make_shared<rigkit::rigComponent>());
	packs->registerPack(std::make_shared<rigkit::rigMusicComponent>());
	packs->registerPack(std::make_shared<rigkit::rigSystems>());
	packs->registerPack(std::make_shared<rigkit::rigAbletonLink>());
	packs->initAll();
	packs->setupAll();

	auto* ecs = m_engine->getECSManager();
	if (!ecs) {
		return;
	}

	auto transport = ecs->createEntity("link-transport");
	rigkit::ecs::CMusicTransport tr;
	tr.bpm = 120.f;
	tr.playing = false;
	ecs->addComponent(transport, tr);

	auto clock = ecs->createEntity("link-clock");
	rigkit::ecs::CMusicClock ck;
	ck.ticksPerQuarter = 96;
	ck.externalSync = true;
	ecs->addComponent(clock, ck);

	// Visual proof: center pulse + orbiting phase marker (shared Link phase across instances).
	m_cx = static_cast<float>(window().width) * 0.5f;
	m_cy = static_cast<float>(window().height) * 0.5f;
	m_pulse = rig::makeCircle(*ecs, m_cx, m_cy, 72.f, rig::fill(0.22f, 0.78f, 0.55f), "link-pulse");
	m_orbiter = rig::makeCircle(*ecs, m_cx, m_cy - m_orbitR, 14.f, rig::fill(0.95f, 0.85f, 0.25f),
								"link-phase");

	spdlog::info("link - entities ready; join a Link session (second instance or Link app)");
}

void LinkApp::update(float dt) {
	auto* packs = m_engine->getPackManager();
	auto* linkPack = packs ? packs->getPack<rigkit::rigAbletonLink>().get() : nullptr;
	auto* ecs = m_engine->getECSManager();
	if (!linkPack || !ecs) {
		return;
	}

	// App update runs before SAbletonLink; last* / POD are from the previous frame (fine at 60 Hz).
	const float phase = static_cast<float>(linkPack->lastPhase()); // 0..1 in quantum
	const bool playing = linkPack->lastPlaying();
	const std::size_t peers = linkPack->numPeers();

	if (m_pulse != entt::null && ecs->hasComponent<rigkit::ecs::CTransform>(m_pulse)) {
		auto& xf = ecs->getComponent<rigkit::ecs::CTransform>(m_pulse);
		// Big on quantum downbeat, shrinks through the bar.
		const float s = 0.55f + 0.45f * (1.f - phase);
		xf.scale = {s, s, 1.f};
	}

	if (m_orbiter != entt::null && ecs->hasComponent<rigkit::ecs::CTransform>(m_orbiter)) {
		auto& xf = ecs->getComponent<rigkit::ecs::CTransform>(m_orbiter);
		const float angle = phase * kTwoPi - 1.57079632679f; // 0 phase = top
		xf.position.x = m_cx + std::cos(angle) * m_orbitR;
		xf.position.y = m_cy + std::sin(angle) * m_orbitR;
	}

	if (peers != m_lastPeers) {
		m_lastPeers = peers;
		spdlog::info("link - peers={} tempo={:.2f} beat={:.3f} playing={}", peers,
					 linkPack->lastTempo(), linkPack->lastBeat(), playing);
	}

	m_logAccum += dt;
	if (m_logAccum < 2.0f) {
		return;
	}
	m_logAccum = 0.f;
	spdlog::debug("link - peers={} tempo={:.2f} beat={:.3f} phase={:.3f} playing={}", peers,
				  linkPack->lastTempo(), linkPack->lastBeat(), phase, playing);
}

void LinkApp::draw() {}
