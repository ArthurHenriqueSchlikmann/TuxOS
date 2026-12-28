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
local atacou
local tutorial = true

print("Você acabou de encontrar um inimigo")
repeat
    atacou = virus:atacar()
    if(atacou == 1) then
        player.vida = player.vida - (25 - player.armadura)
        print("Você foi atacado por um golpe crítico")
    end
    if(atacou == 2) then
        player.vida = player.vida - (5 - player.armadura)
        print("Você foi atacado")
    end
    if(atacou == 3) then
        print("O inimigo decidiu não te atacar")
    end

    print("Sua vida é ", player.vida)
    print("Você tem ", player.armadura, " pontos de armadura")
    print("1. Atacar\n2. Se curar\n3. Usar item\n4. Nada")
    io.write("O que você deseja fazer? ")
    local desejo = io.read()
    if desejo == "1" then
        local dano = player:atacar("Espada Basica")
        if dano > 5 then
            print("Você deu um ataque crítico")
        end
        local virus_tutorial_vivo = virus:hit(dano)
        if virus_tutorial_vivo == 0 then
            print("Mais um turno")
        else
            print("Você venceu a primeira batalha")
            tutorial = false
        end
    end
until tutorial == true
print("Até agora programei apenas isso")