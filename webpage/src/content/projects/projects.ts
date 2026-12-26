export const PROJECTS = [
    {
        title: "Neural Amp Emulation",
        description:
            "Emulating a guitar amplifier using an LSTM neural network with a focus on the mathematical foundations, real-time audio processing, and RNN/LSTM architectures.",
        technologies: ["Python", "C++", "PyTorch", "JUCE", "NumPy", "Matplotlib"],
        visual: { src: "/comparison-visuals.html", title: "Comparison Visualization", class: "comparison-visual" }
    },
    {
        title: "Epictl",
        openSource: true,
        description:
            "A command-line tool for managing Epicor Business Process Management directives supporting, CRUD operations, manifest-driven synchronization, validation, and deployment across multiple environments.",
        technologies: ["Python", "Typer", "REST APIs"],
        visual: {
            src: "/epictl-visual.html", title: "Epictl CLI workflow", class: "epictl-visual"
        },
    },

    {
        title: "Epictl VSCode Extension",
        openSource: true,
        description:
            "A Visual Studio Code extension that integrates Epicor BPM development workflows, featuring directive browsing, metadata editing, code previews, manifest management, and compiler diagnostics.",
        technologies: ["TypeScript", "JavaScript", "VSCode API", "REST APIs"],
        visual: {
            src: "/epictl-vscode-visual.html",
            title: "Epictl directive browser and BPM editor",
            class: "epictl-vscode-visual",
        },
    },
    {
        title: "Phase Vocoder Pitch Shifter",
        description:
            "A real-time audio pitch-shifting plugin that implements the Phase Vocoder approach. It uses the Short-Time Fourier Transform, phase correction, and overlap-add synthesis for frequency-domain pitch shifting.",
        technologies: ["C++", "JUCE", "CMake", "Matplotlib"],
        visual: { src: "/frequency-visuals.html", title: "Frequency Visualization", class: "frequency-visual" }
    },
];