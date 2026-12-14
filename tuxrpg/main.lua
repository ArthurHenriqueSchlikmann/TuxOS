#!/usr/bin/luajit

local Item = require("Itens")
local Inimigo = require("Inimigos")
local Player = require("Player")

print("TuxRPG - VERSION 0.1-alpha")
print("O computador de Tux foi invadido por diversos vírus que estão se proliferando")
print("Cabe a você tiralos do computador dele")


local espada_base = Item:new("Espada Básica", "Espada", 10)
local virus = Inimigo:new("SFFJFSJHGS", 1, 1)
local player = Player:new()

print("Você acabou de encontrar um inimigo")
local atacou = virus:atacar()
if(atacou == 1) then
    player.vida = player.vida - (25 - player.armadura)
    print("Você foi atacado por um golpe crítico")
else
    if(atacou == 2) then
        player.vida = player.vida - (5 - player.armadura)
        print("Você foi atacado")
        
    else
        print("O inimigo decidiu não te atacar")
    end
end
print("Sua vida é ", player.vida)
print("Você tem ", player.armadura, " pontos de armadura")
print("Atacar\nSe curar\nUsar item\nNada")
io.write("O que você deseja fazer? ")
local desejo = io.read()