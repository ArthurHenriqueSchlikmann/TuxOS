local Inimigos = {}
Inimigos.__index = Inimigos

function Inimigos:new(nome, defesa, dano)
    local vida_inimigo
    local instancia = setmetatable({}, self)
    instancia.nome = nome
    instancia.defesa = defesa
    instancia.dano = dano
    if nome == "virus" then
        vida_inimigo = 5
    else
        vida_inimigo = 1
    end
    instancia.vida = vida_inimigo
    return instancia
end

function Inimigos:atacar()
    local probabilidade = math.random(1, 5)
    if(probabilidade == 4) then
        return 1
    end
    if(probabilidade == 3 or probabilidade == 5) then
        return 2
    else
        return 3
    end
end

function Inimigos:hit(dano)
    if Inimigos.vida > dano then
        Inimigos.vida = Inimigos.vida - dano
        return 0
    else
        return 1
    end
end

return Inimigos