#pragma once

#include <memory>
#include <cstddef>

#include "core/pack/IPack.h"

namespace ableton {
class Link;
}

namespace rigkit {

class MEcs;

/**
 * @brief Optional Ableton Link fulfillment for music clock / transport POD.
 * @details Leaf pack (GPLv2+ via Link SDK). Each Update writes
 * `CMusicClock` entities with `externalSync` and mirrors tempo / playhead onto
 * `CMusicTransport`. No Contract schema named after Ableton - product protocol
 * stays in this pack.
 *
 * Linking an app against this pack obligates that app under the GPL unless you
 * hold Ableton's commercial Link license. See pack LICENSE.
 */
class rigAbletonLink : public IPack {
  public:
	rigAbletonLink();
	~rigAbletonLink() override;

	bool init() override;
	void setup() override;
	void cleanup() override;

	void setLinkEnabled(bool enabled);
	bool linkEnabled() const { return m_enabled; }

	void setStartStopSync(bool enabled);
	bool startStopSync() const { return m_startStopSync; }

	void setQuantum(double beats);
	double quantum() const { return m_quantum; }

	std::size_t numPeers() const;
	double lastTempo() const { return m_lastTempo; }
	double lastBeat() const { return m_lastBeat; }
	double lastPhase() const { return m_lastPhase; }
	bool lastPlaying() const { return m_lastPlaying; }

	/** @brief Drive clocks/transports from current Link session (also registered as Update). */
	void drive(MEcs& ecs);

  private:
	void ensureLink(double bpm);

	std::unique_ptr<ableton::Link> m_link;
	bool m_enabled = true;
	bool m_startStopSync = true;
	double m_quantum = 4.0;
	double m_lastTempo = 120.0;
	double m_lastBeat = 0.0;
	double m_lastPhase = 0.0;
	bool m_lastPlaying = false;
};

} // namespace rigkit
