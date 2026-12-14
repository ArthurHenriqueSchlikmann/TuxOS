local Item = {}
Item.__index = Item

function Item:new(nome, tipo, durabilidade)
    local instancia = setmetatable({}, self)
    instancia.nome = nome
    instancia.tipo = tipo
    instancia.durabilidade = durabilidade
    return instancia
end

function Item:usar(item)
    if(self.tipo == "Espada") then
        if(self.nome == "Espada Básica") then
            self.dano = 10
        end
    end
end

return Item