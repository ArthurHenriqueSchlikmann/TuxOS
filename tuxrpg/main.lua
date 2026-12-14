#!/usr/bin/luajit

local Item = require("Itens")
local Inimigo = require("Inimigos")
local Player = require("Player")

local espada_base = Item:new("Espada Básica", "Espada", 10)
local virus = Inimigo:new("SFFJFSJHGS", 1, 1)
local player = Player:new()

local atacou = virus:atacar()
if(atacou == 1) then
    player.vida = player.vida - (25 - player.armadura)
else
    if(atacou == 2) then
        player.vida = player.vida - (5 - player.armadura)
    end
end