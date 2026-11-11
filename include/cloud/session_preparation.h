#pragma once
#include <functional>
namespace gd::preparation {
enum class State { Idle, Preparing, Ready, NoSavedSession, Unavailable, Cancelled };
// Enquanto Preparing, a thread é a única dona das APIs gd::; a UI usa só este estado atômico.
bool start(std::function<bool()> foregroundPump = {});
State state();
bool running();
void cancel();
bool finish(); // junta apenas quando concluído; nunca espera pela rede
void stop();   // cancelamento cooperativo + join antes de encerrar SSL/sockets
} // namespace gd::preparation
