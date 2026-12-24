/* CLASSIC SEQ smoke test (v1.5.0): the real processor, a fake DAW transport.
   Checks that sequence notes sound where they should, that the own clock
   plays, that recording lands notes in the track, that mutes silence a track
   and that state survives a save / load. */

#include "PluginProcessor.h"

#include <cmath>
#include <iostream>
#include <memory>

#include <windows.h>

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter();

namespace
{
int failures = 0, checks = 0;

void check (bool ok, const std::string& what)
{
    ++checks;
    if (! ok) { ++failures; std::cerr << "FAIL: " << what << '\n'; }
}

struct FakeHead : juce::AudioPlayHead
{
    double ppq = 0.0, bpm = 120.0;
    bool playing = true;

    juce::Optional<PositionInfo> getPosition() const override
    {
        PositionInfo p;
        p.setBpm (bpm);
        p.setPpqPosition (ppq);
        p.setIsPlaying (playing);
        p.setTimeSignature (TimeSignature { 4, 4 });
        return p;
    }
};

constexpr double kRate = 48000.0;
constexpr int kBlock = 256;

/* Renders `seconds`, returns the mono signal. */
std::vector<float> render (juce::AudioProcessor& p, FakeHead& head, double seconds,
                           juce::MidiBuffer* firstMidi = nullptr)
{
    std::vector<float> out;
    juce::AudioBuffer<float> buf (p.getTotalNumOutputChannels(), kBlock);
    const int blocks = (int) std::ceil (seconds * kRate / kBlock);

    for (int b = 0; b < blocks; ++b)
    {
        juce::MidiBuffer midi;
        if (b == 0 && firstMidi != nullptr)
            midi = *firstMidi;

        buf.clear();
        p.processBlock (buf, midi);

        for (int i = 0; i < kBlock; ++i)
            out.push_back (buf.getSample (0, i));

        if (head.playing)
            head.ppq += kBlock / (kRate * 60.0 / head.bpm);
    }
    return out;
}

double energy (const std::vector<float>& s, double from, double to)
{
    double e = 0.0;
    for (int i = (int) (from * kRate); i < (int) (to * kRate) && i < (int) s.size(); ++i)
        e += (double) s[(size_t) i] * s[(size_t) i];
    return e;
}

juce::var obj (std::initializer_list<std::pair<const char*, juce::var>> props)
{
    auto* o = new juce::DynamicObject();
    for (const auto& p : props)
        o->setProperty (p.first, p.second);
    return juce::var (o);
}

/* Let the processor's 30 Hz timer run (it drains recorded notes). */
void pump (int ms)
{
    const auto end = GetTickCount64() + (ULONGLONG) ms;
    MSG msg;
    while (GetTickCount64() < end)
    {
        while (PeekMessageW (&msg, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage (&msg);
            DispatchMessageW (&msg);
        }
        Sleep (5);
    }
}
} // namespace

#include "AnvilSmoke.h"

int main()
{
    juce::ScopedJuceInitialiser_GUI gui;

    std::unique_ptr<juce::AudioProcessor> base (createPluginFilter());
    auto* p = dynamic_cast<MPC3060AudioProcessor*> (base.get());
    check (p != nullptr, "processor type");
    if (p == nullptr)
        return 1;

    FakeHead head;
    p->setPlayHead (&head);
    p->setPlayConfigDetails (0, 2, kRate, kBlock);
    p->prepareToPlay (kRate, kBlock);
    const double latency = p->getLatencySamples() / kRate;

    // SEQ 01, track 1: kick on beat 1, snare on beat 3 (tick 192).
    p->seqCommand ("seqProps", obj ({ { "seq", 0 }, { "bars", 1 } }));
    p->seqCommand ("toggleStep", obj ({ { "seq", 0 }, { "track", 0 }, { "tick", 0 }, { "pad", 0 }, { "vel", 127 } }));
    p->seqCommand ("toggleStep", obj ({ { "seq", 0 }, { "track", 0 }, { "tick", 192 }, { "pad", 4 }, { "vel", 127 } }));
    auto st = p->seqCommand ("state", obj ({ { "full", true } }));
    check ((int) st["current"]["tracks"][0]["count"] == 2, "two notes entered");

    // ---- follows the DAW: hits at 0 s and 1 s (120 BPM), quiet at 0.5 s.
    head.ppq = 0.0;
    head.playing = true;
    auto a = render (*p, head, 1.6);
    const double hit0 = energy (a, latency, latency + 0.05);
    const double gap = energy (a, latency + 0.55, latency + 0.6);
    const double hit2 = energy (a, latency + 1.0, latency + 1.05);
    check (hit0 > 1.0e-3, "kick plays on beat 1 (" + std::to_string (hit0) + ")");
    check (hit2 > 1.0e-3, "snare plays on beat 3 (" + std::to_string (hit2) + ")");
    check (gap < hit0 * 0.25, "nothing new on beat 2");
    double pre = energy (a, latency + 0.9, latency + 0.99);
    check (pre < hit2 * 0.25, "snare does not come early");

    // ---- mute track 1: silence after the tails die.
    p->seqCommand ("mute", obj ({ { "track", 0 }, { "on", true } }));
    pump (20);
    head.ppq = 0.0;
    p->releaseResources();
    p->prepareToPlay (kRate, kBlock);
    head.playing = false;
    render (*p, head, 0.5);
    head.playing = true;
    auto m = render (*p, head, 1.2);
    check (energy (m, latency + 0.9, latency + 1.1) < 1.0e-6, "muted track is silent");
    p->seqCommand ("mute", obj ({ { "track", 0 }, { "on", false } }));
    pump (20);

    // ---- own clock (DAW stopped, PLAY in the window) at the sequence tempo.
    p->seqCommand ("seqProps", obj ({ { "seq", 0 }, { "tempo", 120.0 } }));
    head.playing = false;
    render (*p, head, 1.0);                    // let the stop settle, tails die
    p->seqCommand ("transport", obj ({ { "action", "play" } }));
    auto f = render (*p, head, 1.3);
    check (energy (f, latency, latency + 0.05) > 1.0e-3, "own clock plays beat 1");
    check (energy (f, latency + 1.0, latency + 1.05) > 1.0e-3, "own clock plays beat 3");
    p->seqCommand ("transport", obj ({ { "action", "stop" } }));
    render (*p, head, 0.3);

    // ---- record: OVERDUB, hit pad 9 (closed hat) while the DAW plays.
    p->seqCommand ("transport", obj ({ { "action", "overdub" } }));
    head.ppq = 1.0;                             // beat 2
    head.playing = true;
    render (*p, head, 0.02);
    p->seqCommand ("padHit", obj ({ { "pad", 8 }, { "vel", 0.9 } }));
    render (*p, head, 0.1);
    pump (150);                                 // timer drains the recorded notes
    st = p->seqCommand ("state", obj ({ { "full", true } }));
    const auto* ev = st["current"]["tracks"][0]["events"].getArray();
    bool recorded = false;
    if (ev != nullptr)
        for (const auto& e : *ev)
            if ((int) e[1] == 8 && std::abs ((int) e[0] - 98) < 8)
                recorded = true;
    check (recorded, "OVERDUB recorded the hat near beat 2 (tick ~98)");
    check ((bool) st["transport"]["canUndo"], "recording is undoable");
    p->seqCommand ("transport", obj ({ { "action", "stop" } }));
    head.playing = false;
    render (*p, head, 0.05);

    p->seqCommand ("undo", {});
    st = p->seqCommand ("state", obj ({ { "full", true } }));
    check ((int) st["current"]["tracks"][0]["count"] == 2, "undo removes the recorded note");

    // ---- NEXT SEQ via the automatable parameter.
    p->seqCommand ("toggleStep", obj ({ { "seq", 1 }, { "track", 0 }, { "tick", 96 }, { "pad", 2 }, { "vel", 127 } }));
    p->seqCommand ("seqProps", obj ({ { "seq", 1 }, { "bars", 1 } }));
    head.ppq = 0.0;
    head.playing = true;
    render (*p, head, 0.2);
    p->seqCommand ("selectSeq", obj ({ { "seq", 1 } }));
    pump (20);
    render (*p, head, 1.0);
    st = p->seqCommand ("state", {});
    check ((int) st["transport"]["requested"] == 1 && (int) st["transport"]["seq"] == 0,
           "SEQ 02 waits for the end of the bar");
    render (*p, head, 1.0);
    st = p->seqCommand ("state", {});
    check ((int) st["transport"]["seq"] == 1, "SEQ 02 plays after the bar line");

    // ---- programs: copy P1 to P2, rename, state round trip.
    p->seqCommand ("copyProgram", obj ({ { "from", 0 }, { "to", 1 } }));
    p->seqCommand ("programName", obj ({ { "program", 1 }, { "name", "DUSTY" } }));
    p->seqCommand ("trackProps", obj ({ { "seq", 0 }, { "track", 3 }, { "program", 1 }, { "name", "PERC" } }));
    p->seqCommand ("song", obj ({ { "steps", juce::Array<juce::var> { juce::Array<juce::var> { 0, 2 }, juce::Array<juce::var> { 1, 1 } } } }));

    juce::MemoryBlock saved;
    p->getStateInformation (saved);

    std::unique_ptr<juce::AudioProcessor> base2 (createPluginFilter());
    auto* q = dynamic_cast<MPC3060AudioProcessor*> (base2.get());
    q->setStateInformation (saved.getData(), (int) saved.getSize());
    auto s2 = q->seqCommand ("state", obj ({ { "full", true }, { "seq", 0 } }));
    check (s2["programNames"][1].toString() == "DUSTY", "program name restored");
    check ((int) s2["current"]["tracks"][3]["program"] == 1 && s2["current"]["tracks"][3]["name"].toString() == "PERC",
           "track program restored");
    check ((int) s2["current"]["tracks"][0]["count"] == 2, "notes restored");
    check (s2["songSteps"].size() == 2, "song restored");
    check ((int) s2["transport"]["requested"] == 1, "sequence parameter restored");

    // ---- MIDI export (grid) lands in Documents/MPC3060/Export/MIDI.
    const auto mid = p->exportSequenceMidi (0, -1, false);
    check (mid.existsAsFile() && mid.getSize() > 30, "sequence exports a .mid");
    if (mid.existsAsFile())
        mid.deleteFile();

    // ---- v1.6.0 LIBRARY: SECTOR-9 disk + Ableton kit into one program, joined name, undo.
    {
        // SECTOR-9's synthetic fixtures (tools/make_fixtures.py in https://github.com/NutsoSix/sector9,
        // commit 81f2776): set SECTOR9_FIXTURES to that folder; without it this check is skipped.
        const auto fixDir = juce::SystemStats::getEnvironmentVariable ("SECTOR9_FIXTURES", {});
        const juce::File fixture = fixDir.isNotEmpty() ? juce::File (fixDir).getChildFile ("akai_hd.iso") : juce::File();
        const juce::File kit808 ("C:/ProgramData/Ableton/Live 12 Suite/Resources/Core Library/Racks/Drum Racks/Drum Machines/808 Core Kit.adg");
        if (! fixture.existsAsFile() || ! kit808.existsAsFile())
            std::cout << "  (library smoke skipped: fixture or Live library missing)\n";
        else
        {
            auto added = p->seqCommand ("libAddDisk", obj ({ { "path", fixture.getFullPathName() } }));
            const auto src = added["id"].toString();
            check ((bool) added["ok"] && src.isNotEmpty(), "libAddDisk adds the image");

            juce::var listed;
            for (int i = 0; i < 100; ++i)
            {
                listed = p->seqCommand ("libList", obj ({ { "source", src } }));
                if (listed["programs"].isArray()) break;
                pump (50);
            }
            check (listed["programs"].size() > 0 && listed["samples"].size() > 0, "mounted disk lists programs and samples");

            // A disk sample onto P3 pad 64, then the 808 kit, then a disk program.
            const auto sampleId = listed["samples"][0]["id"].toString();
            auto r1 = p->seqCommand ("libLoad", obj ({ { "source", src }, { "sample", sampleId }, { "program", 2 }, { "pad", 63 } }));
            check ((bool) r1["ok"], "disk sample loads to a pad");
            pump (800);

            juce::MemoryBlock data;
            kit808.loadFileAsData (data);
            auto r2 = p->seqCommand ("importLive", obj ({ { "name", kit808.getFileName() }, { "base64", juce::Base64::toBase64 (data.getData(), data.getSize()) },
                                                         { "target", "kit" }, { "program", 2 }, { "pad", 0 },
                                                         { "docPath", kit808.getFullPathName() } }));
            check ((bool) r2["ok"] && (int) r2["loaded"] == 16, "808 Core Kit loads 16 pads into P3");
            if (! (bool) r2["ok"] || (int) r2["loaded"] != 16)
                std::cout << "    importLive: " << juce::JSON::toString (r2, true) << "\n";
            pump (1500);
            auto st = p->seqCommand ("state", {});
            const auto name1 = st["programNames"][2].toString();
            check (name1 == "808 CORE KIT", "default program name becomes the kit name (" + name1.toStdString() + ")");

            const auto progId = listed["programs"][0]["id"].toString();
            const auto progName = listed["programs"][0]["name"].toString().toUpperCase();
            auto r3 = p->seqCommand ("libLoad", obj ({ { "source", src }, { "diskProgram", progId }, { "program", 2 }, { "pad", 32 }, { "as", "kit" } }));
            check ((bool) r3["ok"], "disk program loads as a kit");
            pump (1500);
            st = p->seqCommand ("state", {});
            const auto name2 = st["programNames"][2].toString();
            check (name2.startsWith ("808 CORE KIT + ") && name2.contains (progName.substring (0, 8)),
                   "program name joins each import (" + name2.toStdString() + ")");

            auto hist = p->seqCommand ("libHistory", {});
            check (hist["items"].size() >= 3, "import history records the three imports");
            const auto lastId = hist["items"][0]["id"];
            auto u = p->seqCommand ("libUndo", obj ({ { "id", lastId } }));
            check ((bool) u["ok"] && (int) u["pads"] > 0, "undo the disk program restores its pads");

            auto search = p->seqCommand ("libSearch", obj ({ { "q", progName.substring (0, 4) } }));
            check (search["items"].size() > 0, "search finds the mounted disk's program");

            p->seqCommand ("libRemoveSource", obj ({ { "id", src } }));
        }
    }

    // ---- v1.7.0 REFERENCE SYSTEM on the master, before the limiter.
    {
        auto setP = [p] (const char* id, float real)
        {
            if (auto* prm = p->apvts.getParameter (id))
                prm->setValueNotifyingHost (prm->convertTo0to1 (real));
        };
        auto hit = [&]
        {
            head.playing = false;
            render (*p, head, 1.5);                         // tails die
            juce::MidiBuffer mb;
            mb.addEvent (juce::MidiMessage::noteOn (1, 36, (juce::uint8) 120), 0);
            return render (*p, head, 0.6, &mb);
        };
        auto maxDiff = [] (const std::vector<float>& x, const std::vector<float>& y)
        {
            double d = 0.0;
            for (size_t i = 0; i < x.size() && i < y.size(); ++i) d = std::max (d, (double) std::abs (x[i] - y[i]));
            return d;
        };
        setP ("ref_on", 0.0f);
        const auto off = hit(), off2 = hit();
        const double base = maxDiff (off, off2);
        setP ("ref_on", 1.0f);
        const auto on = hit();
        bool finite = true;
        for (float v : on) finite = finite && std::isfinite (v);
        const double eOff = energy (off, 0.0, 0.6), eOn = energy (on, 0.0, 0.6);
        const double dB = 10.0 * std::log10 (std::max (1.0e-12, eOn) / std::max (1.0e-12, eOff));
        check (eOff > 1.0e-3, "pad hit for the reference system (" + std::to_string (eOff) + ")");
        check (finite && std::abs (dB) < 6.0, "REF SYS on: plays, level close (" + std::to_string (dB) + " dB)");
        check (maxDiff (on, off) > 3.0 * base + 1.0e-4, "REF SYS on changes the sound (" + std::to_string (maxDiff (on, off))
                                                          + " vs instance noise " + std::to_string (base) + ")");
        check (p->getLatencySamples() / kRate == latency, "REF SYS adds no latency");
        setP ("ref_mix", 0.0f);
        const auto dry = hit();
        check (maxDiff (dry, off) <= 1.5 * base + 1.0e-4, "REF SYS Mix 0 % = the dry mix (" + std::to_string (maxDiff (dry, off)) + ")");
        setP ("ref_mix", 100.0f);
        setP ("ref_room", 80.0f);

        juce::MemoryBlock st;
        p->getStateInformation (st);
        std::unique_ptr<juce::AudioProcessor> baseRef (createPluginFilter());
        auto* q = dynamic_cast<MPC3060AudioProcessor*> (baseRef.get());
        if (q != nullptr)
        {
            q->setStateInformation (st.getData(), (int) st.getSize());
            auto* on2 = q->apvts.getRawParameterValue ("ref_on");
            auto* room2 = q->apvts.getRawParameterValue ("ref_room");
            check (on2 != nullptr && room2 != nullptr && on2->load() > 0.5f && std::abs (room2->load() - 80.0f) < 0.2f,
                   "REF SYS settings saved with the session");
        }
        setP ("ref_on", 0.0f);
        setP ("ref_room", 30.0f);
    }

    anvilSmoke (p, head);

    p->releaseResources();
    std::cout << (failures == 0 ? "MPC3060 seq smoke passed: " : "MPC3060 seq smoke FAILED: ")
              << checks - failures << "/" << checks << " checks\n";
    return failures == 0 ? 0 : 1;
}
