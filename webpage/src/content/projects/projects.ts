export const PROJECTS = [
    {
        title: "Neural Amp Emulation",
        description:
            "An investigation into using LSTM neural networks to emulate the nonlinear behavior of guitar amplifiers, with a focus on recurrent architectures, mathematical foundations, and real-time audio processing.",
        technologies: ["Python", "C++", "PyTorch", "JUCE", "NumPy", "Matplotlib"],
    },
    {
        title: "Epictl",
        openSource: true,
        description:
            "A command-line tool for managing Epicor Business Process Management directives supporting, CRUD operations, manifest-driven synchronization, validation, and deployment across multiple environments.",
        technologies: ["Python", "Typer", "REST APIs"],
    },

    {
        title: "Epictl VSCode Extension",
        openSource: true,
        description:
            "A Visual Studio Code extension that integrates Epicor BPM development workflows, featuring directive browsing, metadata editing, code previews, manifest management, and compiler diagnostics.",
        technologies: ["TypeScript", "JavaScript", "VSCode API", "REST APIs"],
    },
    {
        title: "Phase Vocoder Pitch Shifter",
        description:
            "A real-time audio pitch-shifting plugin that implements the Short-Time Fourier Transform, phase correction, and overlap-add synthesis for frequency-domain pitch shifting.",
        technologies: ["C++", "JUCE", "CMake"],
    },
];