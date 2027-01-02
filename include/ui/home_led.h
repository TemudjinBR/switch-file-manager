// Switch File Manager — anel de luz do botão HOME como sinal de atividade.
#pragma once

namespace sfm::ui::home_led {

// Começa a pulsar; chamar de novo enquanto pulsa só renova o prazo. Devolve
// false quando o console ou o controle não oferece o LED: o motivo vai uma vez
// para o sfm_diag e o aplicativo segue igual. Usar só na thread da tela.
bool pulse();
// Apaga e devolve o LED ao sistema. Sem efeito se não estava pulsando.
void off();

#ifdef HOST_TEST
struct Host { bool available = true; int started = 0, stopped = 0; };
inline Host host;
#endif

} // namespace sfm::ui::home_led
