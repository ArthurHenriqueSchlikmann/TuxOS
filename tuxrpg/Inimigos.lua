local Inimigos = {}
Inimigos.__index = Inimigos

function Inimigos:new(nome, defesa, dano)
    local instancia = setmetatable({}, self)
    instancia.nome = nome
    instancia.defesa = defesa
    instancia.dano = dano
    return instancia
end

return Inimigos