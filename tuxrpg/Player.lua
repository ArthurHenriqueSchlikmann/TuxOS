local Player = {}
Player.__index = Player

function Player:new()
    local instancia = setmetatable({}, self)
    instancia.vida = 100
    instancia.armadura = 0
    return instancia
end

function Player:atacar(item)
    local chance = math.random(0, 10)
    local dano
    local ataque
    if item == "Espada Basica" then
        dano = 1
    end
    if chance == 0 then
        ataque = dano
    else
        ataque = dano + 5
    end
    return ataque
end

return Player