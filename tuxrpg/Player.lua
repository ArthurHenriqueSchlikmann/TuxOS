local Player = {}
Player.__index = Player

function Player:new()
    local instancia = setmetatable({}, self)
    instancia.vida = 100
    instancia.armadura = 0
    return instancia
end

return Player