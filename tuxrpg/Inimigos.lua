local Inimigos = {}
Inimigos.__index = Inimigos

function Inimigos:new(nome, defesa, dano)
    local instancia = setmetatable({}, self)
    instancia.nome = nome
    instancia.defesa = defesa
    instancia.dano = dano
    return instancia
end

function Inimigos:atacar()
    local probabilidade = math.random(1, 4)
    if(probabilidade == 4) then
        return 1
    else
        if(probabilidade == 3) then
            return 2
        else
            return 3
        end
    end
end

return Inimigos