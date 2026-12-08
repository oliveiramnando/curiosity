#pragma once

inline constexpr int PARTICLE_SIZE{3};
inline constexpr int CELL_SIZE{PARTICLE_SIZE};

inline constexpr int SCREEN_WIDTH{1000};
inline constexpr int SCREEN_HEIGHT{600};

inline constexpr int COLS{SCREEN_WIDTH / CELL_SIZE};
inline constexpr int ROWS{SCREEN_HEIGHT / CELL_SIZE};
