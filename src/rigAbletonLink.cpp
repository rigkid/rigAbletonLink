#include "rigAbletonLink.h"

#include "core/pack/PackRegistry.h"
#include "core/RigKitEngine.h"
#include "ecs/MEcs.h"
#include "CMusicClock.h"
#include "CMusicTransport.h"

#include <ableton/Link.hpp>
#include <spdlog/spdlog.h>

namespace rigkit {

rigAbletonLink::rigAbletonLink() : IPack("rigAbletonLink") {}

rigAbletonLink::~rigAbletonLink() {
	cleanup();
}

bool rigAbletonLink::init() {
	spdlog::info("[rigAbletonLink] init (Link SDK; app becomes GPLv2+ when linked)");
	return true;
}

void rigAbletonLink::ensureLink(double bpm) {
	if (m_link) {
		return;
	}
	m_link = std::make_unique<ableton::Link>(bpm);
	m_link->enable(m_enabled);
	m_link->enableStartStopSync(m_startStopSync);
	m_lastTempo = bpm;
}

void rigAbletonLink::setup() {
	auto* engine = getEngine();
	if (!engine || !engine->getECSManager()) {
		return;
	}
	auto* ecs = engine->getECSManager();

	double startBpm = 120.0;
	for (auto e : ecs->view<ecs::CMusicTransport>()) {
		startBpm = ecs->getComponent<ecs::CMusicTransport>(e).bpm;
		break;
	}
	ensureLink(startBpm);

	ecs->registerSystem("SAbletonLink", SystemPhase::Update,
						[this](MEcs& e, float) { drive(e); });

	spdlog::info("[rigAbletonLink] setup - enabled={} startStopSync={} quantum={}", m_enabled,
				 m_startStopSync, m_quantum);
}

void rigAbletonLink::cleanup() {
	if (m_link) {
		m_link->enable(false);
	}
	m_link.reset();
}

void rigAbletonLink::setLinkEnabled(bool enabled) {
	m_enabled = enabled;
	if (m_link) {
		m_link->enable(enabled);
	}
}

void rigAbletonLink::setStartStopSync(bool enabled) {
	m_startStopSync = enabled;
	if (m_link) {
		m_link->enableStartStopSync(enabled);
	}
}

void rigAbletonLink::setQuantum(double beats) {
	if (beats > 0.0) {
		m_quantum = beats;
	}
}

std::size_t rigAbletonLink::numPeers() const {
	return m_link ? m_link->numPeers() : 0;
}

void rigAbletonLink::drive(MEcs& ecs) {
	if (!m_enabled || !m_link) {
		return;
	}

	const auto state = m_link->captureAppSessionState();
	const auto now = m_link->clock().micros();
	const double beat = state.beatAtTime(now, m_quantum);
	const double phaseInQuantum = state.phaseAtTime(now, m_quantum);
	const double phase01 = (m_quantum > 0.0) ? (phaseInQuantum / m_quantum) : 0.0;
	const double tempo = state.tempo();
	const bool playing = state.isPlaying();

	m_lastTempo = tempo;
	m_lastBeat = beat;
	m_lastPhase = phase01;
	m_lastPlaying = playing;

	for (auto e : ecs.view<ecs::CMusicClock>()) {
		auto& clock = ecs.getComponent<ecs::CMusicClock>(e);
		if (!clock.externalSync) {
			continue;
		}
		clock.syncBeat = static_cast<float>(beat);
		clock.syncPhase = static_cast<float>(phase01);
		clock.phaseTicks = static_cast<float>(beat * static_cast<double>(clock.ticksPerQuarter));
		if (clock.syncPeriodBars <= 0.f && m_quantum > 0.0) {
			clock.syncPeriodBars = static_cast<float>(m_quantum / 4.0);
		}
	}

	for (auto e : ecs.view<ecs::CMusicTransport>()) {
		auto& tr = ecs.getComponent<ecs::CMusicTransport>(e);
		tr.bpm = static_cast<float>(tempo);
		tr.positionBeats = static_cast<float>(beat);
		if (m_startStopSync) {
			tr.playing = playing;
		}
	}
}

} // namespace rigkit

namespace {
struct rigAbletonLinkRegistrar {
	rigAbletonLinkRegistrar() {
		rigkit::PackRegistry::instance().addFactory("rigAbletonLink", []() {
			return std::shared_ptr<rigkit::IPack>(std::make_shared<rigkit::rigAbletonLink>());
		});
	}
};
static rigAbletonLinkRegistrar rigAbletonLink_auto_reg;
} // namespace
