#pragma once
// Columns are English, Brazilian Portuguese and Spanish.
// All UI strings use UTF-8. Keep printf arguments identical across columns.
namespace lang {
inline unsigned index = 0;
struct Text {
    const char* values[3];
    const char* operator()() const { return values[index < 3 ? index : 0]; }
};
inline constexpr Text loader{{"Missing loader function", "Função ausente no loader", "Falta una función del cargador"}};
inline constexpr Text shortcut{{"ViceNights | L1 + Right", "ViceNights | L1 + Direita", "ViceNights | L1 + Derecha"}};
inline constexpr Text noPad{{"Controller unavailable", "Controle indisponível", "Mando no disponible"}};
inline constexpr Text vehicleBlocked{{"Unsupported vehicle", "Veículo incompatível", "Vehículo no compatible"}};
inline constexpr Text privacy{{"She wants privacy. Close the roof.", "Ela pede privacidade. Feche a capota.", "Pide privacidad. Cierra la capota."}};
inline constexpr Text occupied{{"Seat occupied", "Banco ocupado", "Asiento ocupado"}};
inline constexpr Text park{{"Stop the car to invite", "Pare o carro para chamar", "Detén el auto para invitar"}};
inline constexpr Text cinematic{{"Exit cinematic view", "Saia da câmera cinematográfica", "Sal de la cámara cinematográfica"}};
inline constexpr Text none{{"No passenger available", "Sem passageira disponível", "No hay pasajeras disponibles"}};
inline constexpr Text declined{{"Invitation declined", "Convite recusado", "Invitación rechazada"}};
inline constexpr Text interrupted{{"Stopped at %.1f s - %s", "Interrompido em %.1f s - %s", "Interrumpido a los %.1f s - %s"}};
inline constexpr Text lost{{"Companion lost", "Vínculo perdido", "Vínculo perdido"}};
inline constexpr Text boardFailed{{"Boarding not confirmed", "Embarque não confirmado", "No se confirmó el embarque"}};
inline constexpr Text noCamera{{"Camera unavailable. No charge.", "Câmera indisponível. Sem cobrança.", "Cámara no disponible. Sin cargo."}};
inline constexpr Text low{{"Insufficient BuckMe balance", "Saldo insuficiente no BuckMe", "Saldo insuficiente en BuckMe"}};
inline constexpr Text failed{{"Payment unconfirmed. Check your balance.", "Débito não confirmado. Confira o saldo.", "Pago sin confirmar. Revisa el saldo."}};
inline constexpr Text cancel{{"Canceled", "Cancelado", "Cancelado"}};
inline constexpr Text end{{"Finished", "Fim", "Fin"}};
inline constexpr Text invalid{{"Vehicle or NPC unavailable", "Veículo ou NPC indisponível", "Vehículo o NPC no disponible"}};
inline constexpr Text frame{{"Car out of frame", "Carro fora do quadro", "Auto fuera de cuadro"}};
inline constexpr Text pad{{"Controller", "Controle", "Mando"}};
inline constexpr Text driver{{"Driver", "Motorista", "Conductor"}};
inline constexpr Text passenger{{"Passenger", "Passageira", "Pasajera"}};
inline constexpr Text camera{{"Camera", "Câmera", "Cámara"}};
inline constexpr Text moving{{"Car moving", "Carro em movimento", "Auto en movimiento"}};
inline constexpr Text duration{{"Duration", "Duração", "Duración"}};
inline constexpr Text price{{"Price", "Preço", "Precio"}};
inline constexpr Text sway{{"Car sway", "Balanço", "Balanceo"}};
inline constexpr Text spawn{{"Spawn passenger", "Gerar passageira", "Crear pasajera"}};
inline constexpr Text chance{{"Acceptance rate", "Chance de aceite", "Prob. de aceptar"}};
inline constexpr Text reset{{"Restore defaults", "Restaurar padrões", "Restablecer"}};
inline constexpr Text info{{"Passenger invitations", "Convites para o carro", "Invitar a pasajeras"}};
inline constexpr Text timeInfo{{"Fixed camera duration", "Tempo de câmera fixa", "Duración de cámara fija"}};
inline constexpr Text priceInfo{{"Amount charged at start", "Valor cobrado ao iniciar", "Importe al iniciar"}};
inline constexpr Text swayInfo{{"Car movement intensity", "Intensidade do movimento", "Intensidad del balanceo"}};
inline constexpr Text spawnInfo{{"Pick a model and confirm", "Escolha o modelo e confirme", "Elige modelo y confirma"}};
inline constexpr Text chanceInfo{{"9 PM to 5 AM  |  10% steps", "21h às 5h  |  Ajuste de 10%", "21 a 5 h  |  Pasos del 10%"}};
inline constexpr Text resetInfo{{"30 s, $50, normal sway", "30 s, $50 e balanço normal", "30 s, $50 y balanceo normal"}};
inline constexpr Text enabled{{"On", "Ativo", "Activo"}};
inline constexpr Text disabled{{"Off", "Desativado", "Inactivo"}};
inline constexpr Text normal{{"Normal", "Normal", "Normal"}};
inline constexpr Text soft{{"Gentle", "Suave", "Suave"}};
inline constexpr Text off{{"Off", "Desligado", "Apagado"}};
inline constexpr Text keys{{"L1 + Right", "L1 + Direita", "L1 + Derecha"}};
inline constexpr Text back{{"Back   O", "Voltar   O", "Volver   O"}};
inline constexpr Text pay{{"Start for $%d  |  Bond -5", "Iniciar por $%d  |  Relação -5", "Iniciar por $%d  |  Vínculo -5"}};
inline constexpr Text dismiss{{"Ask her to leave", "Pedir para sair", "Pedirle que salga"}};
inline constexpr Text joined{{"Temporary companion", "Acompanhante temporária", "Acompañante temporal"}};
inline constexpr Text unavailable{{"Companion unavailable", "Acompanhante indisponível", "Acompañante no disponible"}};
inline constexpr Text oldFlag{{"Car already marked as stolen", "Carro já marcado como roubado", "Auto ya marcado como robado"}};
inline constexpr Text flag{{"Car marked as stolen", "Carro marcado como roubado", "Auto marcado como robado"}};
inline constexpr Text restored{{"Car status restored", "Estado do carro restaurado", "Estado del auto restaurado"}};
inline constexpr Text noBond{{"Relationship unavailable", "Relacionamento indisponível", "Relación no disponible"}};
inline constexpr Text locked{{"Relationship locked", "Relacionamento bloqueado", "Relación bloqueada"}};
inline constexpr Text minimum{{"Relationship at minimum", "Relacionamento no mínimo", "Relación al mínimo"}};
inline constexpr Text noRead{{"Unable to read relationship", "Leitura indisponível", "No se pudo leer la relación"}};
inline constexpr Text noDrop{{"Relationship change unconfirmed", "Queda no relacionamento não confirmada", "Cambio de relación sin confirmar"}};
inline constexpr Text bond{{"Jason and Lucia | Relationship %d -> %d", "Jason e Lucia | Relacionamento %d -> %d", "Jason y Lucia | Relación %d -> %d"}};
inline constexpr Text created{{"Passenger spawned", "Passageira criada", "Pasajera creada"}};
inline constexpr Text spawnFailed{{"Spawn failed. Try an open area.", "Falha ao gerar. Tente em local aberto.", "Error al crear. Busca un espacio abierto."}};
inline constexpr Text nearby{{"A passenger is already nearby", "Já existe uma passageira por perto", "Ya hay una pasajera cerca"}};
inline constexpr Text noSpawner{{"Spawner unavailable", "Gerador indisponível", "Generador no disponible"}};
inline constexpr Text language{{"Language", "Idioma", "Idioma"}};
inline constexpr Text languageInfo{{"Use left or right to switch", "Use esquerda ou direita", "Usa izquierda o derecha"}};
inline constexpr Text languageName{{"English", "Português", "Español"}};
}
