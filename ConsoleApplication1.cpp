#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <optional>
#include <vector>
#include <iterator>
#include <iostream>
#include <ctime>
using namespace sf;
using namespace std;

int tim_vi_tri_mau(vector<Color> thutumau, Color mau) {
    for (size_t i = 0; i < thutumau.size(); i++) {
        if (thutumau[i] == mau) {
            return i;
        }
    }
    return -1;
}
void hoan_doi(vector<CircleShape>& danhsachbong, int i, int j) {
    CircleShape temp = danhsachbong[i];
    danhsachbong[i] = danhsachbong[j];
    danhsachbong[j] = temp;
}
int main()
{
    srand(static_cast<unsigned int>(time(0)));
    RenderWindow window(VideoMode({ 2550,1500 }), "SortingVisualizer");
    Image icon;
    if (icon.loadFromFile("png/circle.png")) {
        window.setIcon(icon);
    }
    else return -1;
    window.setFramerateLimit(100);
    int fps = 100;
    Color background;
    Font ariel;
    if (!ariel.openFromFile("arial/ARIAL.ttf")) {
        cout << "Khong tim thay font nay" << endl;
        return -1;
    }
    Font pridi;
    if (!pridi.openFromFile("pridi/Pridi-Regular.ttf")) {
        cout << "Khong tim thay font nay" << endl;
        return -1;
    }
    Font arielbd;
    if (!arielbd.openFromFile("arial/ARIALBD.ttf")) {
        cout << "Khong tim thay font nay" << endl;
        return -1;
	}
    SoundBuffer sound_click;
    SoundBuffer sound_pop;
    SoundBuffer sound_done;
    SoundBuffer sound_bubble;
    SoundBuffer sound_error;
	SoundBuffer sound_bg_music;

    sound_click.loadFromFile("sound/click.wav");
    sound_done.loadFromFile("sound/done.wav");
    sound_pop.loadFromFile("sound/pop.wav");
    sound_bubble.loadFromFile("sound/Cpop.wav");
    sound_error.loadFromFile("sound/Error.wav");
	sound_bg_music.loadFromFile("sound/bg_music.wav");

    Sound pop_am_thanh(sound_pop);
    Sound click_am_thanh(sound_click);
    Sound done_am_thanh(sound_done);
    Sound bubble_am_thanh(sound_bubble);
    Sound error_am_thanh(sound_error);
	Sound bg_music_am_thanh(sound_bg_music);
	pop_am_thanh.setVolume(10);
	bubble_am_thanh.setVolume(10);
	bg_music_am_thanh.setVolume(10);
    bg_music_am_thanh.setLooping(true);
	bg_music_am_thanh.play();

    Text speed_display(arielbd), chu6(arielbd), noti_char(ariel), main_note(arielbd), text_gd3(arielbd), text_gd2(arielbd), text_gd1(arielbd), huong2(arielbd), huong1(arielbd), Sorting(arielbd), text_restart(arielbd), text_repick(arielbd), text_start(arielbd), chu(arielbd), chu2(arielbd), chu3(arielbd), chu4(arielbd), chu5(arielbd), text_xac_nhan(arielbd), text_chon_lai(arielbd), text_xac_nhan_2(arielbd), text_chon_lai_2(arielbd), text_tu_chon(arielbd), text_random(arielbd), text_done(arielbd);

    noti_char.setCharacterSize(35);
    noti_char.setFillColor(Color::Black);

    Texture tex_logo;
    if (!tex_logo.loadFromFile("png/logo.png")) {
        return -1;
    }
    tex_logo.setSmooth(true);

    chu.setString("Ball Sorting Project - PBL 1");
    chu.setFillColor(Color::Black);
    chu.setCharacterSize(50);
    FloatRect bounds = chu.getLocalBounds();
    chu.setOrigin({ bounds.position.x, bounds.position.y + bounds.size.y / 2.0f });
    chu.setPosition({ 2550.0f / 2.0f - 1070.0f, 90.0f });

    Sprite logo(tex_logo);
    bounds = logo.getGlobalBounds();
    logo.setOrigin({ bounds.position.x , bounds.position.y + bounds.size.y / 2.0f });
    logo.setPosition({ 2550.0f / 2.0f - 1210.0f, 100.0f });
    logo.setScale({ 0.1f, 0.1f });

    int clock = 0, clock2 = 0, clock3 = 0, clock4 = 0, clock5 = 0, clock6 = 0, swap_count_int = 0, compare_count_int = 0, noti_int = 0;
    background = Color::White;

    Texture tex_line_1;
    if (!tex_line_1.loadFromFile("png/line_1.png")) {
        return -1;
    }
    Texture tex_in4;
    if (!tex_in4.loadFromFile("png/in4.png")) {
        return -1;
    }
    Texture tex_main_ball;
    if (!tex_main_ball.loadFromFile("png/main_ball.png")) {
        return -1;
    }
    Texture tex_main;
    if (!tex_main.loadFromFile("png/main.png")) {
        return -1;
    }
    Texture tex_refresh;
    if (!tex_refresh.loadFromFile("png/refresh.png")) {
        return -1;
    }
    Texture tex_shuffle;
    if (!tex_shuffle.loadFromFile("png/shuffle.png")) {
        return -1;
    }
    Texture tex_confetti;
    if (!tex_confetti.loadFromFile("png/confetti.png")) {
        return -1;
    }
    Texture tex_ha_lan;
    if (!tex_ha_lan.loadFromFile("png/ha_lan.png")) {
        return -1;
    }
    Texture tex_non_mute;
    if (!tex_non_mute.loadFromFile("png/non_mute.png")) {
        return -1;
    }
    Texture tex_mute;
    if (!tex_mute.loadFromFile("png/mute.png")) {
        return -1;
    }
    Texture tex_exit;
    if (!tex_exit.loadFromFile("png/exit.png")) {
        return -1;
	}
    Texture tex_pick_back;
    if (!tex_pick_back.loadFromFile("png/pick_back.png")) {
        return -1;
	}
    Texture tex_deco;
    if (!tex_deco.loadFromFile("png/deco.png")) {
        return -1;
	}
    Sprite line_1(tex_line_1);
    line_1.setColor(Color(155, 89, 182));
    line_1.setPosition({ 2550.0f / 2.0f - 1070.0f, 130.0f });

    RectangleShape line_2({ 2300.f, 2.f });
    line_2.setFillColor(Color(203, 213, 225));
    line_2.setOutlineThickness(2.0f);
    line_2.setOutlineColor(Color(203, 213, 225));
    bounds = line_2.getLocalBounds();
    line_2.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    line_2.setPosition({ 2550.0f / 2.0f, 630.0f });

	Sprite exit(tex_exit);
	bounds = exit.getGlobalBounds();
	exit.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
	exit.setPosition({ 2550.0f / 2.0f + 1200.0f - 50.0f, 120.0f });
	exit.setScale({ 0.09f, 0.09f });

    Sprite non_mute(tex_non_mute);
	bounds = non_mute.getLocalBounds();
	non_mute.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
	non_mute.setPosition({ 2550.0f / 2.0f + 1200.0f - 50.0f, 230.0f });
	non_mute.setScale({ 0.11f, 0.11f });

	Sprite mute(tex_mute);
	bounds = mute.getLocalBounds();
	mute.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    mute.setPosition({ 2550.0f / 2.0f + 1200.0f - 50.0f, 230.0f });
	mute.setScale({ 0.11f, 0.11f });

    Sprite main(tex_main);
    bounds = main.getLocalBounds();
    main.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    main.setPosition({ 2550.0f / 2.0f, 870.0f });

    Sprite main_ball(tex_main_ball);
    main_ball.setColor(Color(245, 245, 245));
    bounds = main_ball.getLocalBounds();
    main_ball.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    main_ball.setPosition({ 2550.0f / 2.0f, 1070.0f });

    Texture tex_nut;
    if (!tex_nut.loadFromFile("png/nut_bam.png")) {
        return -1;
    }
    Texture arrow;
    if (!arrow.loadFromFile("png/arrow.png")) {
        return -1;
    }
    Texture swap;
    if (!swap.loadFromFile("png/swap.png")) {
        return -1;
    }
    Texture compare;
    if (!compare.loadFromFile("png/compare.png")) {
        return -1;
    }
    Texture tex_square;
    if (!tex_square.loadFromFile("png/square.png")) {
        return -1;
    }
    Texture tex_repick;
    if (!tex_repick.loadFromFile("png/repick.png")) {
        return -1;
    }
    Texture tex_bubble;
    if (!tex_bubble.loadFromFile("png/bubble.png")) {
        return -1;
    }
    Texture tex_gnome;
    if (!tex_gnome.loadFromFile("png/gnome.png")) {
        return -1;
    }
    Texture tex_selection;
    if (!tex_selection.loadFromFile("png/selection.png")) {
        return -1;
    }
    Texture tex_start;
    if (!tex_start.loadFromFile("png/start.png")) {
        return -1;
    }
    Texture tex_speed_up;
    if (!tex_speed_up.loadFromFile("png/speed_up.png")) {
        return -1;
    }
    Texture tex_noti;
    if (!tex_noti.loadFromFile("png/noti.png")) {
        return -1;
	}
    Texture tex_order_icon;
    if (!tex_order_icon.loadFromFile("png/order_icon.png")) {
        return -1;
    }
    Texture tex_color_icon;
    if (!tex_color_icon.loadFromFile("png/color_icon.png")) {
        return -1;
    }
    Texture tex_gnome_button;
    if (!tex_gnome_button.loadFromFile("png/gnome_button.png")) {
        return -1;
	}
	Texture tex_selection_button;
    if (!tex_selection_button.loadFromFile("png/selection_button.png")) {
        return -1;
	}
	Texture tex_dutch_button;
    if (!tex_dutch_button.loadFromFile("png/dutch_button.png")) {
        return -1;
	}
    Texture tex_arrow_back;
    if (!tex_arrow_back.loadFromFile("png/arrow_back.png")) {
        return -1;
    }
    Texture tex_end;
    if (!tex_end.loadFromFile("png/end.png")) {
        return -1;
	}
    Texture tex_shadow;
    if (!tex_shadow.loadFromFile("png/shadow.png")) {
        return -1;
    }
	tex_arrow_back.setSmooth(true);
	tex_dutch_button.setSmooth(true);
	tex_gnome_button.setSmooth(true);
	tex_selection_button.setSmooth(true);
	tex_color_icon.setSmooth(true);
	tex_order_icon.setSmooth(true);
	tex_noti.setSmooth(true);
	tex_pick_back.setSmooth(true);
    tex_speed_up.setSmooth(true);
    tex_nut.setSmooth(true);
    arrow.setSmooth(true);
    swap.setSmooth(true);
    compare.setSmooth(true);
    tex_square.setSmooth(true);
    tex_repick.setSmooth(true);
    tex_ha_lan.setSmooth(true);

   
    Sprite nut_bam(tex_nut);
    bounds = nut_bam.getLocalBounds();
    nut_bam.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    nut_bam.setPosition({ 2550.0f / 2.0f - 1100.0f, 270.0f });
    nut_bam.setScale({ 1.1f, 1.1f });

    Sprite nut_bam_2(tex_gnome_button);
    bounds = nut_bam_2.getLocalBounds();
    nut_bam_2.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    nut_bam_2.setPosition({ 2550.0f / 2.0f - 860.0f, 270.0f });
    nut_bam_2.setScale({ 1.1f, 1.1f });

    Sprite nut_bam_3(tex_selection_button);
    bounds = nut_bam_3.getLocalBounds();
    nut_bam_3.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    nut_bam_3.setPosition({ 2550.0f / 2.0f - 620.0f, 270.0f });
    nut_bam_3.setScale({ 1.1f, 1.1f });

    Sprite nut_bam_4(tex_dutch_button);
    bounds = nut_bam_4.getLocalBounds();
    nut_bam_4.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    nut_bam_4.setPosition({ 2550.0f / 2.0f - 380.0f, 270.0f });
    nut_bam_4.setScale({ 1.1f, 1.1f });

    Sprite bubble_icon(tex_bubble);
    bounds = bubble_icon.getLocalBounds();
    bubble_icon.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    bubble_icon.setPosition({ 2550.0f / 2.0f - 1030.0f, 270.0f });
    bubble_icon.setScale({ 0.08f, 0.08f });

    chu3.setString("Bubble");
    chu3.setCharacterSize(35);
    bounds = chu3.getLocalBounds();
    chu3.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    chu3.setPosition({ 2550.0f / 2.0f - 1110.0f, 270.0f });
    chu3.setFillColor(Color(30, 58, 95));

    Sprite gnome_icon(tex_gnome);
    bounds = gnome_icon.getLocalBounds();
    gnome_icon.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    gnome_icon.setPosition({ 2550.0f / 2.0f - 800.0f, 270.0f });
    gnome_icon.setScale({ 0.08f, 0.08f });

    chu4.setString("Gnome");
    chu4.setCharacterSize(35);
    bounds = chu4.getLocalBounds();
    chu4.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    chu4.setPosition({ 2550.0f / 2.0f - 880.0f, 270.0f });
    chu4.setFillColor(Color(90, 62, 133));

    Sprite selection_icon(tex_selection);
    bounds = selection_icon.getLocalBounds();
    selection_icon.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    selection_icon.setPosition({ 2550.0f / 2.0f - 540.0f, 270.0f });
    selection_icon.setScale({ 0.07f, 0.07f });

    chu5.setString("Selection");
    chu5.setCharacterSize(35);
    bounds = chu5.getLocalBounds();
    chu5.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    chu5.setPosition({ 2550.0f / 2.0f - 640.0f, 270.0f });
    chu5.setFillColor(Color(45, 106, 79));

    Sprite dutch_icon(tex_ha_lan);
    bounds = dutch_icon.getLocalBounds();
    dutch_icon.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    dutch_icon.setPosition({ 2550.0f / 2.0f - 325.0f, 270.0f });
    dutch_icon.setScale({ 0.02f, 0.02f });

    chu6.setString("Dutch");
    chu6.setCharacterSize(35);
    bounds = chu6.getLocalBounds();
    chu6.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    chu6.setPosition({ 2550.0f / 2.0f - 400.0f, 270.0f });
    chu6.setFillColor(Color(176, 96, 26));

    Sprite chon_lai_thu_tu(tex_repick);
    bounds = chon_lai_thu_tu.getLocalBounds();
    chon_lai_thu_tu.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    chon_lai_thu_tu.setPosition({ 2550.0f / 2.0f + 750, 740.0f });

	Sprite arrow_back(tex_arrow_back);
    bounds = arrow_back.getLocalBounds();
    arrow_back.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    arrow_back.setPosition({ 2550.0f / 2.0f + 750, 740.0f });

    Sprite chon_lai_mau(tex_repick);
    bounds = chon_lai_mau.getLocalBounds();
    chon_lai_mau.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    chon_lai_mau.setPosition({ 2550.0f / 2.0f + 750, 450.0f });

    Sprite arrow_back_2(tex_arrow_back);
    bounds = arrow_back_2.getLocalBounds();
    arrow_back_2.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    arrow_back_2.setPosition({ 2550.0f / 2.0f + 750, 450.0f });

    Sprite xac_nhan(tex_nut);
    bounds = xac_nhan.getLocalBounds();
    xac_nhan.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    xac_nhan.setPosition({ 2550.0f / 2.0f - 150.0f,580.0f });

    text_xac_nhan.setString("Confirm");
    text_xac_nhan.setCharacterSize(35);
    bounds = text_xac_nhan.getLocalBounds();
    text_xac_nhan.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    text_xac_nhan.setPosition({ 2550.0f / 2.0f - 150.0f, 580.0f });
    text_xac_nhan.setFillColor(Color(21, 156, 62));

    Sprite chon_lai(tex_nut);
    bounds = chon_lai.getLocalBounds();
    chon_lai.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    chon_lai.setPosition({ 2550.0f / 2.0f + 150.0f, 580.0f });

    text_chon_lai.setString("Repick");
    text_chon_lai.setCharacterSize(35);
    bounds = text_chon_lai.getLocalBounds();
    text_chon_lai.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    text_chon_lai.setPosition({ 2550.0f / 2.0f + 150.0f, 580.0f });
    text_chon_lai.setFillColor(Color(107, 34, 201));

    Sprite xac_nhan_2(tex_nut);
    bounds = xac_nhan_2.getLocalBounds();
    xac_nhan_2.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    xac_nhan_2.setPosition({ 2550.0f / 2.0f , 850.0f });

    text_xac_nhan_2.setString("Confirm");
    text_xac_nhan_2.setCharacterSize(35);
    bounds = text_xac_nhan_2.getLocalBounds();
    text_xac_nhan_2.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    text_xac_nhan_2.setPosition({ 2550.0f / 2.0f, 850.0f });
    text_xac_nhan_2.setFillColor(Color(21, 156, 62));


    Sprite tu_chon(tex_nut);
    bounds = tu_chon.getLocalBounds();
    tu_chon.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    tu_chon.setPosition({ 2550.0f / 2.0f - 150.0f, 850.0f });

    text_tu_chon.setString("Custom");
    text_tu_chon.setCharacterSize(35);
    bounds = text_tu_chon.getLocalBounds();
    text_tu_chon.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    text_tu_chon.setPosition({ 2550.0f / 2.0f - 150.0f, 850.0f });
    text_tu_chon.setFillColor(Color::Black);

    Sprite random(tex_nut);
    bounds = random.getLocalBounds();
    random.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    random.setPosition({ 2550.0f / 2.0f + 150.0f, 850.0f });

    text_random.setString("Random");
    text_random.setCharacterSize(35);
    bounds = text_random.getLocalBounds();
    text_random.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    text_random.setPosition({ 2550.0f / 2.0f + 150.0f, 850.0f });
    text_random.setFillColor(Color::Black);

    Sprite done_icon(tex_confetti);
    bounds = done_icon.getLocalBounds();
    done_icon.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    done_icon.setPosition({ 2550.0f / 2.0f - 40.0f, 1320.0f });
    done_icon.setScale({ 0.9f, 0.9f });

    text_done.setString("DONE!");
    text_done.setCharacterSize(35);
    bounds = text_done.getLocalBounds();
    text_done.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    text_done.setPosition({ 2550.0f / 2.0f + 40.0f, 1320.0f });
    text_done.setFillColor(Color(22, 163, 74));

    Sprite start(tex_nut);
    bounds = start.getLocalBounds();
    start.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    start.setPosition({ 2550.0f / 2.0f - 300.0f, 1320.0f });
    start.setScale({ 1.3f, 1.3f });

    Sprite start_icon(tex_start);
    bounds = start_icon.getLocalBounds();
    start_icon.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    start_icon.setPosition({ 2550.0f / 2.0f - 350.0f, 1320.0f });
    start_icon.setScale({ 0.06f, 0.06f });

    text_start.setString("Start");
    text_start.setCharacterSize(35);
    bounds = text_start.getLocalBounds();
    text_start.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    text_start.setPosition({ 2550.0f / 2.0f - 270.0f, 1320.0f });
    text_start.setFillColor(Color(21, 156, 62));

    Sprite repick(tex_nut);
    bounds = repick.getLocalBounds();
    repick.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    repick.setPosition({ 2550.0f / 2.0f + 300.0f, 1320.0f });
    repick.setScale({ 1.3f, 1.3f });

    Sprite repick_icon(tex_shuffle);
    bounds = repick_icon.getLocalBounds();
    repick_icon.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    repick_icon.setPosition({ 2550.0f / 2.0f + 240.0f, 1320.0f });
    repick_icon.setScale({ 0.07f, 0.07f });

    text_repick.setString("Repick");
    text_repick.setCharacterSize(35);
    bounds = text_repick.getLocalBounds();
    text_repick.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    text_repick.setPosition({ 2550.0f / 2.0f + 330.0f, 1320.0f });
    text_repick.setFillColor(Color(126, 87, 194));

    Sprite restart(tex_nut);
    bounds = restart.getLocalBounds();
    restart.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    restart.setPosition({ 2550.0f / 2.0f - 300.0f, 1320.0f });
    restart.setScale({ 1.3f, 1.3f });

    Sprite restart_icon(tex_refresh);
    bounds = restart_icon.getLocalBounds();
    restart_icon.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    restart_icon.setPosition({ 2550.0f / 2.0f - 370.0f, 1320.0f });
    restart_icon.setScale({ 0.06f, 0.06f });

    text_restart.setString("Restart");
    text_restart.setCharacterSize(35);
    bounds = text_restart.getLocalBounds();
    text_restart.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    text_restart.setPosition({ 2550.0f / 2.0f - 270.0f, 1320.0f });
    text_restart.setFillColor(Color(25, 118, 210));

    Sprite Notification(tex_in4);
    bounds = Notification.getLocalBounds();
    Notification.setOrigin({ bounds.position.x , bounds.position.y + bounds.size.y / 2.0f });
    Notification.setPosition({ 2550.0f / 2.0f + 120.0f, 180.0f });

    main_note.setString("Notification");
    main_note.setCharacterSize(35);
    main_note.setFillColor(Color::Black);
    bounds = main_note.getLocalBounds();
    main_note.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    main_note.setPosition({ 2550.0f / 2.0f + 355.0f, 115.0f });

    Sprite noti(tex_noti);
    bounds = noti.getLocalBounds();
    noti.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    noti.setPosition({ 2550.0f / 2.0f + 210.0f, 115.0f });
    noti.setScale({ 0.05f, 0.05f });

    Sprite in4(tex_in4);
    bounds = in4.getLocalBounds();
    in4.setOrigin({ bounds.position.x , bounds.position.y + bounds.size.y / 2.0f });
    in4.setPosition({ 2550.0f / 2.0f + 600.0f, 180.0f });

    Sprite Close(tex_in4);
    bounds = in4.getLocalBounds();
    in4.setOrigin({ bounds.position.x , bounds.position.y + bounds.size.y / 2.0f });
    in4.setPosition({ 2550.0f / 2.0f + 600.0f, 180.0f });

    Text swap_count(ariel), algorithm(arielbd), compare_count(ariel);

    algorithm.setCharacterSize(35);
    algorithm.setFillColor(Color::Black);

    Sprite hoandoi(swap);
    bounds = hoandoi.getLocalBounds();
    hoandoi.setOrigin({ bounds.position.x , bounds.position.y + bounds.size.y / 2.0f });
    hoandoi.setPosition({ 2550.0f / 2.0f + 650.0f, 180.0f });
    hoandoi.setScale({ 0.08f, 0.08f });
    hoandoi.setColor(Color(103, 58, 183));

    swap_count.setString("Swap count : " + to_string(swap_count_int));
    swap_count.setCharacterSize(35);
    bounds = swap_count.getLocalBounds();
    swap_count.setOrigin({ bounds.position.x , bounds.position.y + bounds.size.y / 2.0f });
    swap_count.setPosition({ 2550.0f / 2.0f + 700.0f, 180.0f });
    swap_count.setFillColor(Color::Black);

    Sprite sosanh(compare);
    bounds = sosanh.getLocalBounds();
    sosanh.setOrigin({ bounds.position.x , bounds.position.y + bounds.size.y / 2.0f });
    sosanh.setPosition({ 2550.0f / 2.0f + 650.0f, 240.0f });
    sosanh.setScale({ 0.08f, 0.08f });
    sosanh.setColor(Color(46, 125, 50));

    compare_count.setString("Compare count : " + to_string(compare_count_int));
    compare_count.setCharacterSize(35);
    bounds = compare_count.getLocalBounds();
    compare_count.setOrigin({ bounds.position.x , bounds.position.y + bounds.size.y / 2.0f });
    compare_count.setPosition({ 2550.0f / 2.0f + 700.0f, 240.0f });
    compare_count.setFillColor(Color::Black);

    speed_display.setString("Speed : " + to_string(fps) + " FPS");
    speed_display.setCharacterSize(35);
    bounds = speed_display.getLocalBounds();
    speed_display.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    speed_display.setPosition({ 2550.0f / 2.0f - 80.0f, 1320.0f });
    speed_display.setFillColor(Color::Black);

    Sprite speed_up(tex_speed_up);
    bounds = speed_up.getLocalBounds();
    speed_up.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    speed_up.setPosition({ 2550.0f / 2.0f + 120.0f, 1320.0f });
    speed_up.setScale({ 0.1f, 0.1f });

    Sprite slow_down(tex_speed_up);
    bounds = slow_down.getLocalBounds();
    slow_down.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    slow_down.setPosition({ 2550.0f / 2.0f - 280.0f, 1320.0f });
    slow_down.setScale({ -0.1f, 0.1f });

    Sprite end(tex_end);
    bounds = end.getLocalBounds();
    end.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    end.setPosition({ 2550.0f / 2.0f + 230.0f, 1320.0f });
    end.setScale({ 0.11f, 0.11f });

    Sprite mui_ten(arrow);
    bounds = mui_ten.getLocalBounds();
    mui_ten.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    mui_ten.setPosition({ 2550.0f / 2.0f - 150.0f, 740.0f });
    mui_ten.setScale({ 0.03f, 0.03f });

    Sprite mui_ten_2(arrow);
    bounds = mui_ten_2.getLocalBounds();
    mui_ten_2.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    mui_ten_2.setPosition({ 2550.0f / 2.0f + 150.0f, 740.0f });
    mui_ten_2.setScale({ 0.03f, 0.03f });

    text_gd1.setString("Choose Algorithm");
    text_gd1.setCharacterSize(30);
    bounds = text_gd1.getLocalBounds();
    text_gd1.setOrigin({ bounds.position.x, bounds.position.y + bounds.size.y / 2.0f });
    text_gd1.setPosition({ 2550.0f / 2.0f - 1200, 200.0f });
    text_gd1.setFillColor(Color::Black);

    text_gd2.setString("Color Selection Panel");
    text_gd2.setCharacterSize(40);
    bounds = text_gd2.getLocalBounds();
    text_gd2.setOrigin({ bounds.position.x, bounds.position.y + bounds.size.y / 2.0f });
    text_gd2.setPosition({ 2550.0f / 2.0f - 1050, 425.0f });
    text_gd2.setFillColor(Color::Black);

    Sprite deco(tex_deco);
    bounds = deco.getGlobalBounds();
    deco.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    deco.setPosition({ 2550.0f / 2.0f - 990, 505.0f });
    deco.setScale({ 0.1f, 0.1f });

    Sprite color_icon(tex_color_icon);
    bounds = color_icon.getGlobalBounds();
    color_icon.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    color_icon.setPosition({ 2550.0f / 2.0f - 1130, 445.0f });
    color_icon.setScale({ 0.1f, 0.1f });

    text_gd3.setString("Order Selection Panel");
    text_gd3.setCharacterSize(40);
    bounds = text_gd3.getLocalBounds();
    text_gd3.setOrigin({ bounds.position.x, bounds.position.y + bounds.size.y / 2.0f });
    text_gd3.setPosition({ 2550.0f / 2.0f - 1050, 715.0f });
    text_gd3.setFillColor(Color::Black);

    Sprite deco_2(tex_deco);
    bounds = deco_2.getGlobalBounds();
    deco_2.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    deco_2.setPosition({ 2550.0f / 2.0f - 990, 795.0f });
    deco_2.setScale({ 0.1f, 0.1f });

    Sprite order_icon(tex_order_icon);
    bounds = order_icon.getGlobalBounds();
    order_icon.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    order_icon.setPosition({ 2550.0f / 2.0f - 1130, 735.0f });
    order_icon.setScale({ 0.1f, 0.1f });

    Sprite pick_back(tex_pick_back);
    bounds = pick_back.getLocalBounds();
    pick_back.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    pick_back.setPosition({ 2550.0f / 2.0f , 960.0f });
    vector <CircleShape> danhsachbong;
    vector <Color> maudachon;
    vector <Color> thutumau;
    vector <CircleShape> bongthutumau;

    vector<Sprite> listChoose;
    int indexDangChon_1 = -1;

    float toaDoX_1[3] = { 2550.0f / 2.0f - 400.0f, 2550.0f / 2.0f, 2550.0f / 2.0f + 400.0f };
    Sprite square_1(tex_square);
    bounds = square_1.getLocalBounds();
    square_1.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    square_1.setPosition({ toaDoX_1[0], 450.0f });
    Sprite square_2(tex_square);
    bounds = square_2.getLocalBounds();
    square_2.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    square_2.setPosition({ toaDoX_1[1], 450.0f });
    Sprite square_3(tex_square);
    bounds = square_3.getLocalBounds();
    square_3.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    square_3.setPosition({ toaDoX_1[2], 450.0f });

	Sprite shadow_1(tex_shadow);
	bounds = shadow_1.getLocalBounds();
	shadow_1.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
	shadow_1.setPosition({ toaDoX_1[0], 450.0f });

    Sprite shadow_2(tex_shadow);
    bounds = shadow_2.getLocalBounds();
    shadow_2.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    shadow_2.setPosition({ toaDoX_1[1], 450.0f });

    Sprite shadow_3(tex_shadow);
    bounds = shadow_3.getLocalBounds();
    shadow_3.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    shadow_3.setPosition({ toaDoX_1[2], 450.0f });

    listChoose.push_back(square_1);
    listChoose.push_back(square_2);
    listChoose.push_back(square_3);

    Sprite p_bg(tex_line_1);
	bounds = p_bg.getLocalBounds();
    p_bg.setOrigin({ bounds.position.x, bounds.position.y + bounds.size.y / 2.0f });
	p_bg.setPosition({ 2550.0f / 2.0f - 100.0f, 1220.0f });

	Sprite p_bar(tex_line_1);
	bounds = p_bar.getLocalBounds();
	p_bar.setOrigin({ bounds.position.x, bounds.position.y + bounds.size.y / 2.0f });   
	p_bar.setPosition({ 2550.0f / 2.0f - 100.0f , 1220.0f });
	p_bar.setColor(Color(21, 156, 62));

    vector<Sprite> listChoose_2;
    int indexDangChon_2 = -1;
    float toaDoX_2[3] = { 2550.0f / 2.0f - 300.0f, 2550.0f / 2.0f, 2550.0f / 2.0f + 300.0f };
    float toaDoY_2 = 740.0f;

    square_1.setPosition({ toaDoX_2[0], toaDoY_2 });
    square_1.setScale({ 2.0f / 3.0f, 2.0f / 3.0f });
    square_2.setPosition({ toaDoX_2[1], toaDoY_2 });
    square_2.setScale({ 2.0f / 3.0f, 2.0f / 3.0f });
    square_3.setPosition({ toaDoX_2[2], toaDoY_2 });
    square_3.setScale({ 2.0f / 3.0f, 2.0f / 3.0f });

    listChoose_2.push_back(square_1);
    listChoose_2.push_back(square_2);
    listChoose_2.push_back(square_3);

    Sprite shadow_4(tex_shadow);
    bounds = shadow_4.getLocalBounds();
    shadow_4.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
	shadow_4.setScale({ 2.0f / 3.0f, 2.0f / 3.0f });
    shadow_4.setPosition({ toaDoX_2[0], 740.0f });

    Sprite shadow_5(tex_shadow);
    bounds = shadow_5.getLocalBounds();
    shadow_5.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    shadow_5.setScale({ 2.0f / 3.0f, 2.0f / 3.0f });
    shadow_5.setPosition({ toaDoX_2[1], 740.0f });

    Sprite shadow_6(tex_shadow);
    bounds = shadow_6.getLocalBounds();
    shadow_6.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    shadow_6.setScale({ 2.0f / 3.0f, 2.0f / 3.0f });
    shadow_6.setPosition({ toaDoX_2[2], 740.0f });

    Sprite mark_icon_1(tex_line_1);
    mark_icon_1.setColor(Color::Black);
    bounds = mark_icon_1.getLocalBounds();
    mark_icon_1.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    mark_icon_1.setScale({ 0.5f, 0.5f });
    Sprite mark_icon_2(tex_line_1);
    mark_icon_2.setColor(Color::Black);
    bounds = mark_icon_2.getLocalBounds();
    mark_icon_2.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
    mark_icon_2.setScale({ 0.5f, 0.5f });
    int mark_1, mark_2;

    RectangleShape blur;
    blur.setSize({ 2550.0f, 1500.0f });
	blur.setFillColor(Color(0, 0, 0, 150));
	blur.setPosition({ 0.0f, 0.0f });

    Sprite exit_menu(tex_in4);
	bounds = exit_menu.getLocalBounds();
	exit_menu.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
	exit_menu.setPosition({ 2550.0f / 2.0f, 1500.0f / 2.0f });

    Sprite exit_yes(tex_nut);
	bounds = exit_yes.getLocalBounds();
	exit_yes.setScale({ 1.3f, 1.3f });
	exit_yes.setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
	exit_yes.setPosition({ 2550.0f / 2.0f - 150.0f, 1500.0f / 2.0f + 100.0f });

    vector<Color> danhSachMau = {
    Color::Red,
    Color(255, 165, 0),
    Color::Yellow,
    Color::Green,
    Color::Cyan,
    Color::Blue,
    Color(128, 0, 128)
    };
    int soLuongMau = danhSachMau.size();
    vector<RectangleShape> bangChonMau(soLuongMau);
    float kichThuocO = 50.f;
    float khoangCach = 10.f;
    float tongChieuDai = soLuongMau * kichThuocO + (soLuongMau - 1) * khoangCach;
    float toaDoX_BanDau = (2550.0f / 2.0f) - (tongChieuDai / 2.0f) + (kichThuocO / 2.0f);
    float toaDoY_BanDau = 590.f;

    for (int i = 0; i < soLuongMau; i++) {
        bangChonMau[i].setSize({ kichThuocO, kichThuocO });
        bangChonMau[i].setFillColor(danhSachMau[i]);
        bangChonMau[i].setOutlineThickness(2.f);
        bangChonMau[i].setOutlineColor(Color::Black);

        FloatRect bounds = bangChonMau[i].getLocalBounds();
        bangChonMau[i].setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
        float viTriX = toaDoX_BanDau + i * (kichThuocO + khoangCach);
        bangChonMau[i].setPosition({ viTriX, toaDoY_BanDau });
    }

    vector<RectangleShape> listMauDaChon(3);
    bool chon_tt = false,chon_mau = false,muted = false,khoi_tao_dnf = false, di_len = false, di_xuong = false, guide_done = false, am_thanh_done_bool = false, compare_count_bool = false, create_chose = false, create = false, done = false, tao_random = false, hoan_thanh_gd2 = false, tao_danh_sach_mau_sap_xep = false, hoan_thanh_gd1 = false, ktra = false, dangdoi = false, ktrachu1 = false, ktrachu2 = false, kt_gnome = false, ktrachu3 = false, ktrachu4 = false, ktrachu5 = false, ktra6 = false, ktrachu6 = false, cuasochonmau = false, trung_mau = false;
    int d = 0, thuat_toan = 0;
    float x = 200.0, x2 = 200, y = 1070.0, mti, mtj, X_for_create = 200, i_cu, j_cu, khoangCachX;
    int i = 0; int j = i, dem = 0, giai_doan = 1, check = 0, create_count = 0;

    bool isDragging = false;
    int dragIndex = -1;
    Vector2f originalPosition;
    Vector2f dragStartPos;
    bool dragMoved = false; 

    while (window.isOpen())
    {
        while (const optional n = window.pollEvent())
        {
            if (n->is<Event::Closed>())
                window.close();
            if (const auto* Mouse = n->getIf<Event::MouseMoved>())
            {
                Vector2f mousePos = window.mapPixelToCoords(Mouse->position);
                if (isDragging && dragIndex != -1) {
                    listChoose_2[dragIndex].setPosition(mousePos);
                    dragMoved = true; 
                }

                if (nut_bam.getGlobalBounds().contains(mousePos)) {
                    nut_bam.setScale({ 1.2f, 1.2f });

                }
                else {
                    nut_bam.setScale({ 1.1f, 1.1f });
                }
                if (nut_bam_2.getGlobalBounds().contains(mousePos)) {
                    nut_bam_2.setScale({ 1.2f, 1.2f });
                }
                else {
                    nut_bam_2.setScale({ 1.1f, 1.1f });
                }
                if (nut_bam_3.getGlobalBounds().contains(mousePos)) {
                    nut_bam_3.setScale({ 1.2f, 1.2f });
                }
                else {
                    nut_bam_3.setScale({ 1.1f, 1.1f });
                }
                if (nut_bam_4.getGlobalBounds().contains(mousePos)) {
                    nut_bam_4.setScale({ 1.2f, 1.2f });
                }
                else {
                    nut_bam_4.setScale({ 1.1f, 1.1f });
                }
                if (xac_nhan.getGlobalBounds().contains(mousePos) && hoan_thanh_gd1 == true && giai_doan == 1) {
                    xac_nhan.setScale({ 1.1f, 1.1f });
                    xac_nhan.setColor(Color(235, 249, 239));
                }
                else {
                    xac_nhan.setScale({ 1.0f, 1.0f });
                    xac_nhan.setColor(Color::White);
                }
                if (chon_lai.getGlobalBounds().contains(mousePos) && hoan_thanh_gd1 == true && giai_doan == 1) {
                    chon_lai.setScale({ 1.1f, 1.1f });
                    chon_lai.setColor(Color(243, 237, 255));
                }
                else {
                    chon_lai.setScale({ 1.0f, 1.0f });
                    chon_lai.setColor(Color::White);
                }
                if (xac_nhan_2.getGlobalBounds().contains(mousePos) && hoan_thanh_gd2 == true && giai_doan == 2) {
                    xac_nhan_2.setScale({ 1.1f, 1.1f });
                    xac_nhan_2.setColor(Color(235, 249, 239));
                }
                else {
                    xac_nhan_2.setScale({ 1.0f, 1.0f });
                    xac_nhan_2.setColor(Color::White);
                }

                if (random.getGlobalBounds().contains(mousePos) && giai_doan == 3) {
                    random.setColor(Color(255, 183, 197));
                    random.setScale({ 1.1f, 1.1f });
                }
                else {
                    random.setColor(Color::White);
                    random.setScale({ 1.0f, 1.0f });
                }
                if (tu_chon.getGlobalBounds().contains(mousePos) && giai_doan == 3) {
                    tu_chon.setColor(Color(168, 230, 207));
                    tu_chon.setScale({ 1.1f, 1.1f });
                }
                else {
                    tu_chon.setScale({ 1.0f, 1.0f });
                    tu_chon.setColor(Color::White);
                }
                if (start.getGlobalBounds().contains(mousePos) && giai_doan == 4) {
                    start.setColor(Color(235, 249, 239));
                    start.setScale({ 1.4f, 1.4f });
                }
                else {
                    start.setScale({ 1.3f, 1.3f });
                    start.setColor(Color::White);
                }
                if (repick.getGlobalBounds().contains(mousePos) && (giai_doan == 4 || giai_doan == 5)) {
                    repick.setColor(Color(243, 229, 245));
                    repick.setScale({ 1.4f, 1.4f });
                }
                else {
                    repick.setScale({ 1.3f, 1.3f });
                    repick.setColor(Color::White);
                }
                if (restart.getGlobalBounds().contains(mousePos) && giai_doan == 5) {
                    restart.setColor(Color(227, 242, 253));
                    restart.setScale({ 1.4f, 1.4f });
                }
                else {
                    restart.setScale({ 1.3f, 1.3f });
                    restart.setColor(Color::White);
                }
                if (chon_lai_thu_tu.getGlobalBounds().contains(mousePos)) {
                    chon_lai_thu_tu.setScale({ 1.1f, 1.1f });
                }
                else {
                    chon_lai_thu_tu.setScale({ 1.0f, 1.0f });
                }
                if (chon_lai_mau.getGlobalBounds().contains(mousePos)) {
                    chon_lai_mau.setScale({ 1.1f, 1.1f });
                }
                else {
                    chon_lai_mau.setScale({ 1.0f, 1.0f });
                }
				if (speed_up.getGlobalBounds().contains(mousePos)) {
                    speed_up.setScale({ 0.12f, 0.12f });
                }
                else {
                    speed_up.setScale({ 0.1f, 0.1f });
                }
                if(slow_down.getGlobalBounds().contains(mousePos)) {
                    slow_down.setScale({ -0.12f, 0.12f });
                }
                else {
                    slow_down.setScale({ -0.1f, 0.1f });
				}
                if (non_mute.getGlobalBounds().contains(mousePos)) {
					non_mute.setColor(Color(241, 243, 249));
                }
                else {
					non_mute.setColor(Color::White);
                }
                if (mute.getGlobalBounds().contains(mousePos)) {
                    mute.setColor(Color(241, 243, 249));
                }
                else {
                    mute.setColor(Color::White);
                }
				if (arrow_back.getGlobalBounds().contains(mousePos)) {
                    arrow_back.setScale({ 1.1f, 1.1f });
                }
                else {
                    arrow_back.setScale({ 1.0f, 1.0f });
                }
                if (arrow_back_2.getGlobalBounds().contains(mousePos)) {
                    arrow_back_2.setScale({ 1.1f, 1.1f });
                }
                else {
                    arrow_back_2.setScale({ 1.0f, 1.0f });
                }
                if (end.getGlobalBounds().contains(mousePos)) {
                    end.setScale({ 0.13f, 0.13f });
                }
                else {
                    end.setScale({ 0.11f, 0.11f });
                }
            }
            if (const auto* mouse = n->getIf<Event::MouseButtonPressed>())
            {
                if (mouse->button == Mouse::Button::Left)
                {
                    Vector2f mousePos = window.mapPixelToCoords(mouse->position);

                    if (exit.getGlobalBounds().contains(mousePos)) {
						click_am_thanh.play();
						window.close();
                    }
     
                    if (non_mute.getGlobalBounds().contains(mousePos) && muted == false) {
                        muted = true;
                        click_am_thanh.play();
                        pop_am_thanh.setVolume(0);
                        click_am_thanh.setVolume(0);
                        done_am_thanh.setVolume(0);
                        bubble_am_thanh.setVolume(0);
                        error_am_thanh.setVolume(0);
						bg_music_am_thanh.setVolume(0);
                    }
                    else if (mute.getGlobalBounds().contains(mousePos) && muted == true) {
                        muted = false;
                        pop_am_thanh.setVolume(10);
                        click_am_thanh.setVolume(100);
                        done_am_thanh.setVolume(100);
                        bubble_am_thanh.setVolume(10);
                        error_am_thanh.setVolume(100);
						bg_music_am_thanh.setVolume(10);
                        click_am_thanh.play();
                    }
                    if ((giai_doan == 2 || chon_tt == true)  && !cuasochonmau && !dangdoi) {
                        for (int k = 0; k < 3; k++) {
                            if (listChoose_2[k].getGlobalBounds().contains(mousePos)) {
                                isDragging = true;
                                dragIndex = k;
                                dragMoved = false;
                                originalPosition = listChoose_2[k].getPosition();
                                dragStartPos = mousePos;
                                break;
                            }
                        }
                    }
					if (speed_up.getGlobalBounds().contains(mousePos) && done == false && ktra == true && giai_doan == 5 && fps < 500) {
                        click_am_thanh.play();
                        if (fps < 500) {
                            fps += 25;
                            speed_display.setString("Speed : " + to_string(fps) + " FPS");
                            window.setFramerateLimit(fps);
                        }
                    }
                    else if (speed_up.getGlobalBounds().contains(mousePos) && done == false && ktra == true && giai_doan == 5 && fps == 500) {
                        noti_int = 8;
						error_am_thanh.play();
						clock = 0;
                    }
                    else if (slow_down.getGlobalBounds().contains(mousePos) && done == false && ktra == true && giai_doan == 5 && fps > 25) {
                        click_am_thanh.play();
                        if (fps > 25) {
                            fps -= 25;
                            speed_display.setString("Speed : " + to_string(fps) + " FPS");
							window.setFramerateLimit(fps);
                        }
					}
                    else if (slow_down.getGlobalBounds().contains(mousePos) && done == false && ktra == true && giai_doan == 5 && fps == 25) {
                        noti_int = 9;
                        error_am_thanh.play();
                        clock = 0;
                    }
                    if (chon_lai_mau.getGlobalBounds().contains(mousePos) && giai_doan > 1 && chon_mau == false && giai_doan <= 3 && hoan_thanh_gd1 == true && dangdoi == false && cuasochonmau == false) {
						click_am_thanh.play();
                        chon_mau = true;
						arrow_back_2.setColor(Color(241, 243, 249));
                    } else if (chon_lai_mau.getGlobalBounds().contains(mousePos) && giai_doan > 1 && chon_mau == true && giai_doan <= 3 && hoan_thanh_gd1 == true && dangdoi == false && cuasochonmau == false) {
						click_am_thanh.play();
                        chon_mau = false;
						arrow_back_2.setColor(Color::White);
                    }
                    else if (chon_lai_mau.getGlobalBounds().contains(mousePos)) {
                        noti_int = 7;
                        error_am_thanh.play();
                        clock = 0;
                    }
                    if (chon_mau == true) {
                        for (int i = 0; i < 3; i++) {
                            if (listChoose[i].getGlobalBounds().contains(mousePos) && cuasochonmau == false && giai_doan >=1 && giai_doan <=3) {
                                cuasochonmau = true;
                                indexDangChon_1 = i;
                                listChoose[i].setScale({ 1.1f, 1.1f });
                                if (i == 0) shadow_1.setScale({ 1.1f, 1.1f });
                                else if (i == 1) shadow_2.setScale({ 1.1f, 1.1f });
								else if (i == 2) shadow_3.setScale({ 1.1f, 1.1f });
                                click_am_thanh.play();
                                break;
                            }
                        }
                        for (int i = 0; i < soLuongMau; i++) {
                            if (bangChonMau[i].getGlobalBounds().contains(mousePos)) {
                                bubble_am_thanh.play();
                                if (indexDangChon_1 != -1) {
                                    trung_mau = false;
                                    for (int j = 0; j < 3; j++) {
                                        if (bangChonMau[i].getFillColor() == listChoose[j].getColor()) {
                                            trung_mau = true;
                                            noti_int = 1;
                                            error_am_thanh.play();
                                        }
                                    }
                                    if (trung_mau == false) {
                                        int nho;
                                        for (int j = 0;j < 3;j++) {
                                            if (listChoose_2[j].getColor() == listChoose[indexDangChon_1].getColor()) {
                                                nho = j;
                                            }
                                        }
                                        listChoose[indexDangChon_1].setColor(danhSachMau[i]);
                                        listChoose[indexDangChon_1].setScale({ 1.0f, 1.0f });
										shadow_1.setScale({ 1.0f, 1.0f });
										shadow_2.setScale({ 1.0f, 1.0f });
										shadow_3.setScale({ 1.0f, 1.0f });
                                        cuasochonmau = false;
										listChoose_2[nho].setColor(danhSachMau[i]);
										thutumau.clear();
                                        for (int j = 0; j < 3; j++) {
                                            thutumau.push_back(listChoose_2[j].getColor());
											listMauDaChon[j].setFillColor(listChoose_2[j].getColor());
                                        }
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    if (chon_lai_thu_tu.getGlobalBounds().contains(mousePos) && giai_doan == 2 && hoan_thanh_gd2 == true && dangdoi == false && cuasochonmau == false) {
                        fps = 100;
						speed_display.setString("Speed : " + to_string(fps) + " FPS");
                        window.setFramerateLimit(fps);
                        giai_doan = 2;
                        khoi_tao_dnf = false;
                        am_thanh_done_bool = false;
                        click_am_thanh.play();
                        swap_count_int = 0;
                        compare_count_int = 0;
                        create_count = 0;
                        create_chose = false;
                        tao_danh_sach_mau_sap_xep = false;
                        create = false;
                        X_for_create = 200.f;
                        dem = 0;
                        done = false;
                        check = 0;
                        ktra = false;
                        thutumau.clear();
                        bongthutumau.clear();
                        x = 200.0, x2 = 200;
                        i = 0, d = 0, j = i, dem = 0;
                        indexDangChon_2 = -1;
                        hoan_thanh_gd1 = true;
                        hoan_thanh_gd2 = false;
                    }
                    else if (chon_lai_thu_tu.getGlobalBounds().contains(mousePos) && (giai_doan == 4 || giai_doan == 3) && dangdoi == false && cuasochonmau == false && chon_tt == false) {
                        click_am_thanh.play();
                        chon_tt = true;
						arrow_back.setColor(Color(241, 243, 249));
                    }
                    else if (chon_lai_thu_tu.getGlobalBounds().contains(mousePos) && (giai_doan == 4 || giai_doan == 3) && chon_tt == true && dangdoi == false && cuasochonmau == false) {
                        click_am_thanh.play();
                        chon_tt = false;
						arrow_back.setColor(Color::White); 
                    }
                    else if (chon_lai_thu_tu.getGlobalBounds().contains(mousePos)) {
                        noti_int = 5;
                        error_am_thanh.play();
						clock = 0;
                    }
                    if (nut_bam.getGlobalBounds().contains(mousePos))
                    {
                        click_am_thanh.play();
                        if (ktra == false) {
                            nut_bam.setColor(Color(240, 255, 255));
                            nut_bam_2.setColor(Color::White);
                            nut_bam_3.setColor(Color::White);
                            nut_bam_4.setColor(Color::White);
                            thuat_toan = 1;
                        }
                        else {
                            clock5 = 0;
                            ktrachu5 = true;
                        }
                    }
                    if (nut_bam_2.getGlobalBounds().contains(mousePos))
                    {
                        click_am_thanh.play();
                        if (ktra == false) {
                            nut_bam_2.setColor(Color(243, 237, 255));
                            nut_bam.setColor(Color::White);
                            nut_bam_3.setColor(Color::White);
                            nut_bam_4.setColor(Color::White);
                            thuat_toan = 2;
                        }
                        else {
                            clock5 = 0;
                            ktrachu5 = true;
                        }
                    }
                    if (nut_bam_3.getGlobalBounds().contains(mousePos))
                    {
                        click_am_thanh.play();
                        if (ktra == false) {
                            nut_bam_3.setColor(Color(235, 249, 239));
                            nut_bam.setColor(Color::White);
                            nut_bam_2.setColor(Color::White);
                            nut_bam_4.setColor(Color::White);
                            thuat_toan = 3;
                        }
                        else {
                            clock5 = 0;
                            ktrachu5 = true;
                        }
                    }
                    if (nut_bam_4.getGlobalBounds().contains(mousePos))
                    {
                        click_am_thanh.play();
                        if (ktra == false) {
                            nut_bam_4.setColor(Color(245, 228, 210));
                            nut_bam.setColor(Color::White);
                            nut_bam_2.setColor(Color::White);
                            nut_bam_3.setColor(Color::White);
                            thuat_toan = 4;
                        }
                        else {
                            clock5 = 0;
                            ktrachu5 = true;
                        }
                    }
  /////////////////////////////////////
                    if (!isDragging && hoan_thanh_gd2 == false) {
                        for (int i = 0; i < 3; i++) {
                            if (listChoose[i].getGlobalBounds().contains(mousePos) && cuasochonmau == false && giai_doan == 1 && hoan_thanh_gd1 == false) {
                                cuasochonmau = true;
                                indexDangChon_1 = i;
                                listChoose[i].setScale({ 1.1f, 1.1f });
                                if (i == 0) shadow_1.setScale({ 1.1f, 1.1f });
                                else if (i == 1) shadow_2.setScale({ 1.1f, 1.1f });
                                else if (i == 2) shadow_3.setScale({ 1.1f, 1.1f });
                                click_am_thanh.play();
                                break;
                            }
                            else if (listChoose_2[i].getGlobalBounds().contains(mousePos) && cuasochonmau == false && giai_doan == 1) {
                                clock = 0;
                                error_am_thanh.play();
                                noti_int = 3;
                            }
                        }
                    }

                    if (cuasochonmau == true && giai_doan == 1 && hoan_thanh_gd1 == false) {
                        for (int i = 0; i < soLuongMau; i++) {
                            if (bangChonMau[i].getGlobalBounds().contains(mousePos)) {
                                bubble_am_thanh.play();
                                if (indexDangChon_1 != -1) {
                                    trung_mau = false;
                                    for (int j = 0; j < 3; j++) {
                                        if (bangChonMau[i].getFillColor() == listChoose[j].getColor()) {
                                            trung_mau = true;
                                            noti_int = 1;
                                            error_am_thanh.play();
                                        }
                                    }
                                    if (trung_mau == false) {
                                        listChoose[indexDangChon_1].setColor(danhSachMau[i]);
                                        listChoose[indexDangChon_1].setScale({ 1.0f, 1.0f });
										shadow_1.setScale({ 1.0f, 1.0f });
										shadow_2.setScale({ 1.0f, 1.0f });
										shadow_3.setScale({ 1.0f, 1.0f });
                                        cuasochonmau = false;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    if (hoan_thanh_gd1 == true && giai_doan == 1) {
                        if (xac_nhan.getGlobalBounds().contains(mousePos)) {
                            giai_doan = 2;
                            dem = 0;
                            click_am_thanh.play();
							for (int i = 0; i < 3; i++) {
								listChoose_2[i].setColor(listChoose[i].getColor());
                                thutumau.push_back(listChoose[i].getColor());
                            }
                        }
                        if (chon_lai.getGlobalBounds().contains(mousePos)) {
                            for (int i = 0;i < 3; i++) {
                                listChoose[i].setColor(Color::White);
                                indexDangChon_1 = -1;
                                hoan_thanh_gd1 = false;
                                dem = 0;
                            }
                            click_am_thanh.play();
                        }
                    }
/////////////////////////////////////
                    if (cuasochonmau == true && giai_doan == 2 && hoan_thanh_gd2 == false) {
                        for (int i = 0; i < 3; i++) {
                            if (listMauDaChon[i].getGlobalBounds().contains(mousePos)) {
                                bubble_am_thanh.play();
                                if (indexDangChon_2 != -1) {
                                    trung_mau = false;
                                    for (int j = 0; j < 3; j++) {
                                        if (listMauDaChon[i].getFillColor() == listChoose_2[j].getColor()) {
                                            trung_mau = true;
                                            noti_int = 1;
                                            error_am_thanh.play();
                                            clock = 0;
                                        }
                                    }
                                    if (trung_mau == false) {
                                        listChoose_2[indexDangChon_2].setColor(listMauDaChon[i].getFillColor());
                                        listChoose_2[indexDangChon_2].setScale({ 2.0f / 3.0f, 2.0f / 3.0f });
                                        listChoose_2[indexDangChon_2].setPosition({ toaDoX_2[indexDangChon_2], toaDoY_2 });
                                        cuasochonmau = false;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    if (giai_doan == 3) {
                        if (random.getGlobalBounds().contains(mousePos)) {
                            tao_random = true;
                            giai_doan = 4;
                            click_am_thanh.play();
                        }
                        if (tu_chon.getGlobalBounds().contains(mousePos)) {
                            giai_doan = 4;
                            create = true;
                            click_am_thanh.play();
                        }
                    }
                    if (create == true && giai_doan == 4 && ktra == false) {
                        float toaDoY = y;
                        for (int i = 0; i < 3; i++) {
                            if (listMauDaChon[i].getGlobalBounds().contains(mousePos) && create_count < 50) {
                                pop_am_thanh.play();
                                CircleShape bongMoi(40.f);
                                bongMoi.setFillColor(listMauDaChon[i].getFillColor());
                                danhsachbong.push_back(bongMoi);
                                create_count++;
                                float tongChieuDai = 2080.f;
                                float toaDoX_BanDau = 200.f;
                                if (danhsachbong.size() <= 11) {
                                    for (size_t k = 0; k < danhsachbong.size(); k++) {
                                        danhsachbong[k].setRadius(40.f);
                                        danhsachbong[k].setOutlineThickness(0.f);
                                        danhsachbong[k].setOutlineColor(Color::Black);
                                        bounds = danhsachbong[k].getLocalBounds();
                                        danhsachbong[k].setOrigin({ bounds.position.x, bounds.position.y + bounds.size.y / 2.0f });
                                        danhsachbong[k].setPosition({ toaDoX_BanDau, toaDoY });
                                        toaDoX_BanDau += 200.f;
                                        khoangCachX = 200.f;
                                    }
                                }
                                else {
                                    khoangCachX = tongChieuDai / (danhsachbong.size() - 1);
                                    float radius = khoangCachX * 0.2f;

                                    for (size_t k = 0; k < danhsachbong.size(); k++) {
                                        danhsachbong[k].setRadius(radius);
                                        danhsachbong[k].setOutlineThickness(0.0f);
                                        danhsachbong[k].setOutlineColor(Color::Black);
                                        float viTriX = toaDoX_BanDau + k * khoangCachX;
                                        bounds = danhsachbong[k].getLocalBounds();
                                        danhsachbong[k].setOrigin({ bounds.position.x, bounds.position.y + bounds.size.y / 2.0f });
                                        danhsachbong[k].setPosition({ viTriX, toaDoY });
                                    }
                                }
                                break;
                            }
                            else if (listMauDaChon[i].getGlobalBounds().contains(mousePos) && create_count >= 50) {
                                noti_int = 6;
                                error_am_thanh.play();
                                clock = 0;
                            }
                        }
                    }
                    if (hoan_thanh_gd2 == true && giai_doan == 2) {
                        if (xac_nhan_2.getGlobalBounds().contains(mousePos)) {
                            giai_doan = 3;
                            dem = 0;
                            thutumau.clear();
                            for (int i = 0; i < 3; i++) {
                                thutumau.push_back(listChoose_2[i].getColor());
                            }
                            click_am_thanh.play();
                        }
                       
                    }
                    if (giai_doan == 4 && ktra == false) {
                        if (start.getGlobalBounds().contains(mousePos)) {
                            if (thuat_toan > 0) {
                                ktra = true;
                                giai_doan = 5;
                                create = false;
                            }
                            else if (thuat_toan == 0) {
                                noti_int = 2;
                                clock = 0;
                                error_am_thanh.play();
                            }
                            click_am_thanh.play();
                        }
                        if (repick.getGlobalBounds().contains(mousePos)) {
                            am_thanh_done_bool = false;
                            click_am_thanh.play();
                            swap_count_int = 0;
                            compare_count_int = 0;
                            create_count = 0;
                            X_for_create = 200.f;
                            create_chose = false;
                            giai_doan = 3;
                            check = 0;
                            create = false;
                            tao_random = false;
                            danhsachbong.clear();
                            done = false;
                            ktra = false;
                            i = 0;
                            j = i;
                            d = 0;
                        }
                    }
                    if (end.getGlobalBounds().contains(mousePos) && giai_doan == 5 && done == false && dangdoi == true) {
                        dangdoi = false;
                        di_len = false;
                        di_xuong = false;
                        vector <CircleShape> temp = danhsachbong;
                        danhsachbong.clear();
                        for (int j = 0; j < 3; j++) {
                            for (int i = 0; i < temp.size();i++) {
                                if (temp[i].getFillColor() == thutumau[j]) {
                                    danhsachbong.push_back(temp[i]);
                                }
                            }
                        }
                        float toaDoX_BanDau = 200.f;
                        for (size_t k = 0; k < danhsachbong.size(); k++) {
                            danhsachbong[k].setOutlineThickness(0.f);
                            float viTriX = toaDoX_BanDau + k * khoangCachX;
                            danhsachbong[k].setPosition({ viTriX, y });
                        }
                        done = true;
                        ktra = false;
                    }
                    else if (giai_doan == 5 && done == true) {
                        if (repick.getGlobalBounds().contains(mousePos)) {
                            fps = 100;
							speed_display.setString("Speed : " + to_string(fps) + " FPS");
                            window.setFramerateLimit(fps);
                            khoi_tao_dnf = false;
                            guide_done = true;
                            am_thanh_done_bool = false;
                            click_am_thanh.play();
                            swap_count_int = 0;
                            compare_count_int = 0;
                            create_count = 0;
                            giai_doan = 3;
                            X_for_create = 200.f;
                            check = 0;
                            tao_random = false;
                            danhsachbong.clear();
                            done = false;
                            ktra = false;
                            create = false;
                            create_chose = false;
                            i = 0;
                            j = i;
                            d = 0;
                        }
                        if (restart.getGlobalBounds().contains(mousePos)) {
                            fps = 100;
							speed_display.setString("Speed : " + to_string(fps) + " FPS");
                            window.setFramerateLimit(fps);
                            khoi_tao_dnf = false;
                            am_thanh_done_bool = false;
                            click_am_thanh.play();
                            swap_count_int = 0;
                            compare_count_int = 0;
                            create_count = 0;
                            create_chose = false;
                            tao_danh_sach_mau_sap_xep = false;
                            create = false;
                            X_for_create = 200.f;
                            dem = 0;
                            done = false;
                            check = 0;
                            giai_doan = 1;
                            ktra = false;
                            thuat_toan = 0;
                            danhsachbong.clear();
                            thutumau.clear();
                            bongthutumau.clear();
                            maudachon.clear();
                            x = 200.0, x2 = 200;
                            i = 0, d = 0, j = i, dem = 0;
                            nut_bam.setColor(Color::White);
                            nut_bam_2.setColor(Color::White);
                            nut_bam_3.setColor(Color::White);
                            nut_bam_4.setColor(Color::White);
                            indexDangChon_1 = -1;
                            indexDangChon_2 = -1;
                            hoan_thanh_gd1 = false;
                            hoan_thanh_gd2 = false;
                            for (int i = 0;i < 3;i++) {
                                listChoose[i].setColor(Color::White);
                                listChoose_2[i].setColor(Color::White);
                            }
                        }
                    }
                }
                if (mouse->button == Mouse::Button::Right) {

                }
            }
            if (const auto* mouseReleased = n->getIf<Event::MouseButtonReleased>())
            {
                if (mouseReleased->button == Mouse::Button::Left)
                {
                    Vector2f mousePos = window.mapPixelToCoords(mouseReleased->position);

                    if (isDragging && dragIndex != -1)
                    {
                        float distMoved = abs(mousePos.x - dragStartPos.x) + abs(mousePos.y - dragStartPos.y);
                        if (distMoved < 10.f && !dragMoved && hoan_thanh_gd2 == false)
                        {
                            listChoose_2[dragIndex].setPosition(originalPosition);
                            listChoose_2[dragIndex].setScale({ 0.8f, 0.8f });
                            click_am_thanh.play();
                        }
                        else
                        {
                            // Là drag -> tìm ô đích dựa vào tọa độ cố định toaDoX_2[]
                            bool swapped = false;

                            for (int k = 0; k < 3; k++) {
                                if (k != dragIndex) {
                                    // So sánh với tọa độ GỐC cố định toaDoX_2[k], toaDoY_2
                                    // thay vì getGlobalBounds() của sprite đang di chuyển
                                    float dx = abs(mousePos.x - toaDoX_2[k]);
                                    float dy = abs(mousePos.y - toaDoY_2);
                                    if (dx < 80.f && dy < 80.f) {
                                        // Hoán đổi màu giữa 2 ô
                                        Color tempColor = listChoose_2[dragIndex].getColor();
                                        listChoose_2[dragIndex].setColor(listChoose_2[k].getColor());
                                        listChoose_2[k].setColor(tempColor);

                                        // Trả ô về vị trí gốc
                                        listChoose_2[dragIndex].setPosition(originalPosition);
                                        listChoose_2[dragIndex].setScale({ 2.0f / 3.0f, 2.0f / 3.0f });
                                        listChoose_2[k].setScale({ 2.0f / 3.0f, 2.0f / 3.0f });

                                        // Cập nhật lại mảng thứ tự màu
                                        thutumau.clear();
                                        for (int m = 0; m < 3; m++) {
                                            thutumau.push_back(listChoose_2[m].getColor());
                                        }

                                        pop_am_thanh.play();
                                        swapped = true;
                                        break;
                                    }
                                }
                            }

                            // Thả ra ngoài: trả ô về vị trí gốc
                            if (!swapped) {
                                listChoose_2[dragIndex].setPosition(originalPosition);
                                listChoose_2[dragIndex].setScale({ 2.0f / 3.0f, 2.0f / 3.0f });
                            }
                        }
                        // Reset trạng thái drag
                        isDragging = false;
                        dragIndex = -1;
                        dragMoved = false;
                    }
                }
            }
        }
        if (giai_doan > 3) {
			chon_mau = false;
			arrow_back_2.setColor(Color::White);
        }
        if (giai_doan == 5) {
			chon_mau = false;
			arrow_back.setColor(Color::White);
        }
        if (giai_doan == 1) {
            while (dem < 3) {
                if (listChoose[dem].getColor() != Color::White) {
                    dem++;
                }
                else {
                    break;
                }
            }
            if (dem == 3) hoan_thanh_gd1 = true;
        }
        if (giai_doan == 2) {
            if (listChoose_2[0].getColor() != Color::White && listChoose_2[1].getColor() != Color::White && listChoose_2[2].getColor() != Color::White) hoan_thanh_gd2 = true;
        }
        if (giai_doan == 2 && tao_danh_sach_mau_sap_xep == false) {
            float kichThuocO_2 = 50.f;
            float khoangCach_2 = 10.f;
            float tongChieuDai_2 = 3 * kichThuocO_2 + (3 - 1) * khoangCach_2;
            float toaDoX_BanDau_2 = (2550.0f / 2.0f) - (tongChieuDai_2 / 2.0f) + (kichThuocO_2 / 2.0f);
            float toaDoY_BanDau_2 = 850.f;
            for (int i = 0; i < 3; i++) {
                listMauDaChon[i].setSize({ kichThuocO_2, kichThuocO_2 });
                listMauDaChon[i].setFillColor(listChoose[i].getColor());
                listMauDaChon[i].setOutlineThickness(2.f);
                listMauDaChon[i].setOutlineColor(Color::Black);
                FloatRect bounds = listMauDaChon[i].getLocalBounds();
                listMauDaChon[i].setOrigin({ bounds.position.x + bounds.size.x / 2.0f, bounds.position.y + bounds.size.y / 2.0f });
                float viTriX = toaDoX_BanDau_2 + i * (kichThuocO_2 + khoangCach_2);
                listMauDaChon[i].setPosition({ viTriX, toaDoY_BanDau_2 });
            }
            tao_danh_sach_mau_sap_xep = true;
        }
        if (tao_random == true) {
            danhsachbong.clear();
            int minBong = 5;
            int maxBong = 50;
            int soLuongBong = rand() % (maxBong - minBong + 1) + minBong;

            float toaDoX_BanDau = 200.f;
            khoangCachX = 2080 / (soLuongBong - 1);
            float radius = khoangCachX * 0.2f;
            float toaDoY = y;
            if (soLuongBong <= 11) {
                for (int i = 0; i < soLuongBong; i++) {
                    CircleShape bongMoi(40.0f);
                    int randomIndex = rand() % thutumau.size();
                    bongMoi.setFillColor(thutumau[randomIndex]);

                    khoangCachX = 200.0f;
                    float viTriX = toaDoX_BanDau + i * khoangCachX;
                    bounds = bongMoi.getLocalBounds();
                    bongMoi.setOrigin({ bounds.position.x, bounds.position.y + bounds.size.y / 2.0f });
                    bongMoi.setPosition({ viTriX, toaDoY });
                    danhsachbong.push_back(bongMoi);
                }
            }
            else {
                for (int i = 0; i < soLuongBong; i++) {
                    CircleShape bongMoi(radius);
                    int randomIndex = rand() % thutumau.size();
                    bongMoi.setFillColor(thutumau[randomIndex]);

                    float viTriX = toaDoX_BanDau + i * khoangCachX;
                    bounds = bongMoi.getLocalBounds();
                    bongMoi.setOrigin({ bounds.position.x, bounds.position.y + bounds.size.y / 2.0f });
                    bongMoi.setPosition({ viTriX, toaDoY });
                    danhsachbong.push_back(bongMoi);
                }
            }
            tao_random = false;
        }
        if (create == true && giai_doan == 4 && ktra == false && create_chose == false) {
            for (int i = 0;i < 3;i++) {
                listMauDaChon[i].setPosition({ listMauDaChon[i].getPosition().x,960.0f });
            }
            create_chose = true;
        }
        if (giai_doan == 5 && done != true) {
            if (danhsachbong.size() <= 1) {
                done = true;
                ktra = false;
            }
            check = 0;
            while (check < danhsachbong.size() - 1 && done == false) {
                if (tim_vi_tri_mau(thutumau, danhsachbong[check].getFillColor()) <= tim_vi_tri_mau(thutumau, danhsachbong[check + 1].getFillColor())) {
                    check++;
                }
                else break;
            }
            if (check == danhsachbong.size() - 1) {
                done = true;
                ktra = false;
            }
        }
        if (ktra == true && thuat_toan == 1 && thutumau.size() > 0 && danhsachbong.size() > 0) {
            float R = danhsachbong[0].getRadius();
            float mt_y = y - (141.4f - 1.78f * R);
            if (compare_count_bool == false) {
                compare_count_int++;
                compare_count_bool = true;
            }
            int vi_tri_i = tim_vi_tri_mau(thutumau, danhsachbong[i].getFillColor());
            int vi_tri_i1 = tim_vi_tri_mau(thutumau, danhsachbong[i + 1].getFillColor());
            if (vi_tri_i > vi_tri_i1) {
                if (dangdoi == false) {
                    mti = danhsachbong[i + 1].getPosition().x;
                    mtj = danhsachbong[i].getPosition().x;
                }
                if (abs(danhsachbong[i].getPosition().y - y) <= 2.5f && abs(danhsachbong[i].getPosition().x - (mti - khoangCachX)) <= 2.5f) {
                    di_len = true;
                    di_xuong = false;
                    dangdoi = true;
                }
                if (dangdoi == true && di_len == true) {
                    danhsachbong[i].setOutlineThickness(5.f);
                    danhsachbong[i + 1].setOutlineThickness(5.f);
                    danhsachbong[i].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[i + 1].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[i].move({ 0, -2.5 });
                    danhsachbong[i + 1].move({ 0, 2.5 });
                    if (abs(danhsachbong[i].getPosition().y - mt_y) <= 2.5f) {
                        danhsachbong[i].setPosition({ danhsachbong[i].getPosition().x, mt_y });
                        di_len = false;
                        di_xuong = false;
                        dangdoi = true;
                    }
                }
                if (abs(danhsachbong[i].getPosition().y - mt_y) <= 2.5f && abs(danhsachbong[i].getPosition().x - mti) <= 2.5f) {
                    di_len = false;
                    di_xuong = true;
                    dangdoi = true;
                }
                if (dangdoi == true && di_xuong == true) {
                    danhsachbong[i].setOutlineThickness(5.f);
                    danhsachbong[i + 1].setOutlineThickness(5.f);
                    danhsachbong[i].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[i + 1].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[i].move({ 0, 2.5 });
                    danhsachbong[i + 1].move({ 0, -2.5 });
                    if (abs(danhsachbong[i].getPosition().y - y) <= 2.5f) {
                        danhsachbong[i].setPosition({ danhsachbong[i].getPosition().x, y });
                        di_len = false;
                        di_xuong = false;
                        dangdoi = true;
                    }
                }
                if (abs(danhsachbong[i].getPosition().x - mti) > 2.5f && di_len == false && di_xuong == false) {
                    danhsachbong[i].setOutlineThickness(5.f);
                    danhsachbong[i + 1].setOutlineThickness(5.f);
                    danhsachbong[i].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[i + 1].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[i].move({ 2.5, 0 });
                    danhsachbong[i + 1].move({ -2.5, 0 });
                    dangdoi = true;
                }
                if (abs(danhsachbong[i].getPosition().x - mti) <= 2.5f && di_len == false && di_xuong == false && danhsachbong[i].getPosition().y == y) {
                    danhsachbong[i].setOutlineThickness(0.f);
                    danhsachbong[i + 1].setOutlineThickness(0.f);
                    danhsachbong[i].setPosition({ mti, y });
                    danhsachbong[i + 1].setPosition({ mtj, y });
                    hoan_doi(danhsachbong, i, i + 1);
                    dangdoi = false;
                    swap_count_int++;
                }
            }
            if (dangdoi == false && i < danhsachbong.size() - 2) {
                i++;
                compare_count_bool = false;
            }
            else if (dangdoi == false && i == danhsachbong.size() - 2) {
                i = 0;
                compare_count_bool = false;
            }
        }
        if (ktra == true && thuat_toan == 2 && thutumau.size() > 0 && danhsachbong.size() > 0) {
            float R = danhsachbong[0].getRadius();
            float mt_y = y - (141.4f - 1.78f * R);
            if (compare_count_bool == false) {
                compare_count_int++;
                compare_count_bool = true;
            }
            int vi_tri_i = tim_vi_tri_mau(thutumau, danhsachbong[i].getFillColor());
            int vi_tri_i1 = tim_vi_tri_mau(thutumau, danhsachbong[i + 1].getFillColor());
            if (vi_tri_i > vi_tri_i1) {
                if (dangdoi == false) {
                    mti = danhsachbong[i + 1].getPosition().x;
                    mtj = danhsachbong[i].getPosition().x;
                }
                if (abs(danhsachbong[i].getPosition().y - y) <= 2.5f && abs(danhsachbong[i].getPosition().x - (mti - khoangCachX)) <= 2.5f) {
                    di_len = true;
                    di_xuong = false;
                    dangdoi = true;
                }
                if (dangdoi == true && di_len == true) {
                    danhsachbong[i].setOutlineThickness(5.f);
                    danhsachbong[i + 1].setOutlineThickness(5.f);
                    danhsachbong[i].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[i + 1].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[i].move({ 0, -2.5 });
                    danhsachbong[i + 1].move({ 0, 2.5 });
                    if (abs(danhsachbong[i].getPosition().y - mt_y) <= 2.5f) {
                        di_len = false;
                        di_xuong = false;
                        dangdoi = true;
                    }
                }
                if (abs(danhsachbong[i].getPosition().y - mt_y) <= 2.5f && abs(danhsachbong[i].getPosition().x - mti) <= 2.5f) {
                    di_len = false;
                    di_xuong = true;
                    dangdoi = true;
                }
                if (dangdoi == true && di_xuong == true) {
                    danhsachbong[i].setOutlineThickness(5.f);
                    danhsachbong[i + 1].setOutlineThickness(5.f);
                    danhsachbong[i].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[i + 1].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[i].move({ 0, 2.5 });
                    danhsachbong[i + 1].move({ 0, -2.5 });
                    if (abs(danhsachbong[i].getPosition().y - y) <= 2.5f) {
                        di_len = false;
                        di_xuong = false;
                        dangdoi = true;
                    }
                }
                if (abs(danhsachbong[i].getPosition().x - mti) > 2.5f && di_len == false && di_xuong == false) {
                    danhsachbong[i].setOutlineThickness(5.f);
                    danhsachbong[i + 1].setOutlineThickness(5.f);
                    danhsachbong[i].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[i + 1].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[i].move({ 2.5, 0 });
                    danhsachbong[i + 1].move({ -2.5, 0 });
                    dangdoi = true;
                }
                if (abs(danhsachbong[i].getPosition().x - mti) <= 2.5f && di_len == false && di_xuong == false && abs(danhsachbong[i].getPosition().y - y) <= 2.5f) {
                    danhsachbong[i].setOutlineThickness(0.f);
                    danhsachbong[i + 1].setOutlineThickness(0.f);
                    danhsachbong[i].setOutlineColor(Color::Black);
                    danhsachbong[i + 1].setOutlineColor(Color::Black);
                    danhsachbong[i].setPosition({ mti, y });
                    danhsachbong[i + 1].setPosition({ mtj, y });
                    hoan_doi(danhsachbong, i, i + 1);
                    dangdoi = false;
                    swap_count_int++;
                    if (i > 0) {
                        compare_count_bool = false;
                        i--;
                        kt_gnome = true;
                    }
                    else {
                        kt_gnome = false;
                    }
                }
            }
            else {
                kt_gnome = false;
            }
            if (dangdoi == false && i < (int)danhsachbong.size() - 2 && kt_gnome == false) {
                i++;
                compare_count_bool = false;
            }
            else if (dangdoi == false && i == (int)danhsachbong.size() - 2 && kt_gnome == false) {
                i = 0;
                compare_count_bool = false;
            }
        }
        if (ktra == true && thuat_toan == 3 && thutumau.size() > 0 && danhsachbong.size() > 0) {
            float R = danhsachbong[0].getRadius();
            float mt_y = y - (141.4f - 1.78f * R);
            if (compare_count_bool == false) {
                compare_count_int++;
                compare_count_bool = true;
            }
            if (danhsachbong[i].getFillColor() != thutumau[d] && danhsachbong[j].getFillColor() == thutumau[d]) {
                if (dangdoi == false) {
                    i_cu = danhsachbong[i].getPosition().x;
                    j_cu = danhsachbong[j].getPosition().x;
                    mti = danhsachbong[j].getPosition().x;
                    mtj = danhsachbong[i].getPosition().x;
                }
                if (abs(danhsachbong[i].getPosition().y - y) <= 2.5f && abs(danhsachbong[i].getPosition().x - i_cu) <= 2.5f) {
                    di_len = true;
                    di_xuong = false;
                    dangdoi = true;
                }
                if (dangdoi == true && di_len == true) {
                    danhsachbong[i].setOutlineThickness(5.f);
                    danhsachbong[j].setOutlineThickness(5.f);
                    danhsachbong[i].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[j].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[i].move({ 0, -2.5 });
                    danhsachbong[j].move({ 0, 2.5 });
                    if (abs(danhsachbong[i].getPosition().y - mt_y) <= 2.5f) {
                        di_len = false;
                        di_xuong = false;
                        dangdoi = true;
                    }
                }
                if (abs(danhsachbong[i].getPosition().y - mt_y) <= 2.5f && abs(danhsachbong[i].getPosition().x - mti) <= 2.5f) {
                    di_len = false;
                    di_xuong = true;
                    dangdoi = true;
                }
                if (dangdoi == true && di_xuong == true) {
                    danhsachbong[i].setOutlineThickness(5.f);
                    danhsachbong[j].setOutlineThickness(5.f);
                    danhsachbong[i].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[j].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[i].move({ 0, 2.5 });
                    danhsachbong[j].move({ 0, -2.5 });
                    if (abs(danhsachbong[i].getPosition().y - y) <= 2.5f) {
                        di_len = false;
                        di_xuong = false;
                        dangdoi = true;
                    }
                }
                if (abs(danhsachbong[i].getPosition().x - mti) > 2.5f && di_len == false && di_xuong == false) {
                    danhsachbong[i].setOutlineThickness(5.f);
                    danhsachbong[j].setOutlineThickness(5.f);
                    danhsachbong[i].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[j].setOutlineColor(Color(160, 82, 45));
                    danhsachbong[i].move({ 2.5, 0 });
                    danhsachbong[j].move({ -2.5, 0 });
                    dangdoi = true;
                }
                if (abs(danhsachbong[i].getPosition().x - mti) <= 2.5f && di_len == false && di_xuong == false && abs(danhsachbong[i].getPosition().y - y) <= 2.5f) {
                    danhsachbong[i].setOutlineThickness(0.f);
                    danhsachbong[j].setOutlineThickness(0.f);
                    danhsachbong[i].setOutlineColor(Color::Black);
                    danhsachbong[j].setOutlineColor(Color::Black);
                    danhsachbong[i].setPosition({ mti, y });
                    danhsachbong[j].setPosition({ mtj, y });
                    hoan_doi(danhsachbong, i, j);
                    dangdoi = false;
                    swap_count_int++;
                    if (dangdoi == false && i < danhsachbong.size() - 1) {
                        i++;
                        compare_count_bool = false;
                    }
                }
            }
            else if (danhsachbong[i].getFillColor() == thutumau[d] && i < danhsachbong.size() - 1) {
                i++;
                j = i;
                if (j != i) compare_count_bool = false;
            }
            if (dangdoi == false && j < danhsachbong.size() - 1) {
                j++;
                compare_count_bool = false;
            }
            else if (dangdoi == false && j == danhsachbong.size() - 1 && d < thutumau.size() - 1) {
                j = i;
                d++;
            }
        }
        if (ktra == true && thuat_toan == 4 && thutumau.size() > 0 && danhsachbong.size() > 0) {
            if (!khoi_tao_dnf) {
                i = 0;
                j = 0;
                d = danhsachbong.size() - 1;
                khoi_tao_dnf = true;
            }

            if (j > d) {
                done = true;
                ktra = false;
                khoi_tao_dnf = false;
            }

            if (!done) {
                float R = danhsachbong[0].getRadius();
                float mt_y = y - (141.4f - 1.78f * R);

                if (compare_count_bool == false) {
                    compare_count_int++;
                    compare_count_bool = true;
                }

                int phan_loai_mau = tim_vi_tri_mau(thutumau, danhsachbong[j].getFillColor());

                if (phan_loai_mau == 0) {
                    if (i != j) {
                        if (dangdoi == false) {
                            i_cu = danhsachbong[i].getPosition().x;
                            j_cu = danhsachbong[j].getPosition().x;
                            mti = danhsachbong[j].getPosition().x;
                            mtj = danhsachbong[i].getPosition().x;
                        }

                        if (abs(danhsachbong[i].getPosition().y - y) <= 2.5f && abs(danhsachbong[i].getPosition().x - i_cu) <= 2.5f) {
                            di_len = true; di_xuong = false; dangdoi = true;
                        }
                        if (dangdoi == true && di_len == true) {
                            danhsachbong[i].setOutlineThickness(5.f); danhsachbong[j].setOutlineThickness(5.f);
                            danhsachbong[i].setOutlineColor(Color(160, 82, 45)); danhsachbong[j].setOutlineColor(Color(160, 82, 45));
                            danhsachbong[i].move({ 0, -2.5 }); danhsachbong[j].move({ 0, 2.5 });
                            if (abs(danhsachbong[i].getPosition().y - mt_y) <= 2.5f) {
                                di_len = false; di_xuong = false; dangdoi = true;
                            }
                        }
                        if (abs(danhsachbong[i].getPosition().y - mt_y) <= 2.5f && abs(danhsachbong[i].getPosition().x - mti) <= 2.5f) {
                            di_len = false; di_xuong = true; dangdoi = true;
                        }
                        if (dangdoi == true && di_xuong == true) {
                            danhsachbong[i].move({ 0, 2.5 }); danhsachbong[j].move({ 0, -2.5 });
                            if (abs(danhsachbong[i].getPosition().y - y) <= 2.5f) {
                                di_len = false; di_xuong = false; dangdoi = true;
                            }
                        }
                        if (abs(danhsachbong[i].getPosition().x - mti) > 2.5f && di_len == false && di_xuong == false) {
                            danhsachbong[i].move({ 2.5, 0 });
                            danhsachbong[j].move({ -2.5, 0 });
                            dangdoi = true;
                        }
                        if (abs(danhsachbong[i].getPosition().x - mti) <= 2.5f && di_len == false && di_xuong == false && abs(danhsachbong[i].getPosition().y - y) <= 2.5f) {
                            danhsachbong[i].setOutlineThickness(0.f); danhsachbong[j].setOutlineThickness(0.f);
                            danhsachbong[i].setPosition({ mti, y }); danhsachbong[j].setPosition({ mtj, y });

                            hoan_doi(danhsachbong, i, j);
                            dangdoi = false;
                            swap_count_int++;

                            i++;
                            j++;
                            compare_count_bool = false;
                        }
                    }
                    else {
                        i++;
                        j++;
                        compare_count_bool = false;
                    }
                }
                else if (phan_loai_mau == 1) {
                    j++;
                    compare_count_bool = false;
                }
                else if (phan_loai_mau == 2) {
                    if (j != d) {
                        if (dangdoi == false) {
                            i_cu = danhsachbong[j].getPosition().x;
                            j_cu = danhsachbong[d].getPosition().x;
                            mti = danhsachbong[d].getPosition().x;
                            mtj = danhsachbong[j].getPosition().x;
                        }

                        if (abs(danhsachbong[j].getPosition().y - y) <= 2.5f && abs(danhsachbong[j].getPosition().x - i_cu) <= 2.5f) {
                            di_len = true;
                            di_xuong = false;
                            dangdoi = true;
                        }
                        if (dangdoi == true && di_len == true) {
                            danhsachbong[j].setOutlineThickness(5.f); danhsachbong[d].setOutlineThickness(5.f);
                            danhsachbong[j].setOutlineColor(Color(160, 82, 45)); danhsachbong[d].setOutlineColor(Color(160, 82, 45));
                            danhsachbong[j].move({ 0, -2.5 }); danhsachbong[d].move({ 0, 2.5 });
                            if (abs(danhsachbong[j].getPosition().y - mt_y) <= 2.5f) {
                                di_len = false;
                                di_xuong = false;
                                dangdoi = true;
                            }
                        }
                        if (abs(danhsachbong[j].getPosition().y - mt_y) <= 2.5f && abs(danhsachbong[j].getPosition().x - mti) <= 2.5f) {
                            di_len = false;
                            di_xuong = true;
                            dangdoi = true;
                        }
                        if (dangdoi == true && di_xuong == true) {
                            danhsachbong[j].move({ 0, 2.5 }); danhsachbong[d].move({ 0, -2.5 });
                            if (abs(danhsachbong[j].getPosition().y - y) <= 2.5f) {
                                di_len = false;
                                di_xuong = false;
                                dangdoi = true;
                            }
                        }
                        if (abs(danhsachbong[j].getPosition().x - mti) > 2.5f && di_len == false && di_xuong == false) {
                            danhsachbong[j].move({ 2.5, 0 });
                            danhsachbong[d].move({ -2.5, 0 });
                            dangdoi = true;
                        }
                        if (abs(danhsachbong[j].getPosition().x - mti) <= 2.5f && di_len == false && di_xuong == false && abs(danhsachbong[j].getPosition().y - y) <= 2.5f) {
                            danhsachbong[j].setOutlineThickness(0.f); danhsachbong[d].setOutlineThickness(0.f);
                            danhsachbong[j].setPosition({ mti, y }); danhsachbong[d].setPosition({ mtj, y });
                            hoan_doi(danhsachbong, j, d);
                            dangdoi = false;
                            swap_count_int++;
                            d--;
                            compare_count_bool = false;
                        }
                    }
                    else {
                        d--;
                        compare_count_bool = false;
                    }
                }
            }
        }
        window.clear(background);
        for (auto& c : bongthutumau)
        {
            window.draw(c);
        }
        for (auto& c : danhsachbong)
        {
            window.draw(c);
        }
        window.draw(main);
        window.draw(main_ball);
        window.draw(nut_bam);
        window.draw(nut_bam_2);
        window.draw(nut_bam_3);
        window.draw(nut_bam_4);
        window.draw(bubble_icon);
        window.draw(gnome_icon);
        window.draw(selection_icon);
        window.draw(dutch_icon);
        window.draw(chu);
        window.draw(chu3);
        window.draw(chu4);
        window.draw(chu5);
        window.draw(chu6);
        window.draw(in4);
        window.draw(Notification);
        window.draw(main_note);
        if (thuat_toan == 1) {
            algorithm.setString("Bubble Sort");
            bounds = algorithm.getLocalBounds();
            algorithm.setOrigin({ bounds.position.x , bounds.position.y + bounds.size.y / 2.0f });
            algorithm.setPosition({ 2550.0f / 2.0f + 650.0f, 120.0f });
        }
        else if (thuat_toan == 2) {
            algorithm.setString("Gnome Sort");
            bounds = algorithm.getLocalBounds();
            algorithm.setOrigin({ bounds.position.x , bounds.position.y + bounds.size.y / 2.0f });
            algorithm.setPosition({ 2550.0f / 2.0f + 650.0f, 120.0f });
        }
        else if (thuat_toan == 3) {
            algorithm.setString("Selection Sort");
            bounds = algorithm.getLocalBounds();
            algorithm.setOrigin({ bounds.position.x , bounds.position.y + bounds.size.y / 2.0f });
            algorithm.setPosition({ 2550.0f / 2.0f + 650.0f, 120.0f });
        }
        else if (thuat_toan == 4) {
            algorithm.setString("Dutch Sort");
            bounds = algorithm.getLocalBounds();
            algorithm.setOrigin({ bounds.position.x , bounds.position.y + bounds.size.y / 2.0f });
            algorithm.setPosition({ 2550.0f / 2.0f + 650.0f, 120.0f });
        }
        else {
            algorithm.setString("No algorithm selected");
            bounds = algorithm.getLocalBounds();
            algorithm.setOrigin({ bounds.position.x , bounds.position.y + bounds.size.y / 2.0f });
            algorithm.setPosition({ 2550.0f / 2.0f + 650.0f, 120.0f });
        }
        window.draw(algorithm);
        compare_count.setString("Compare count : " + to_string(compare_count_int));
        window.draw(compare_count);
        swap_count.setString("Swap count : " + to_string(swap_count_int));
        window.draw(swap_count);
        if (cuasochonmau == true && giai_doan == 1) {
            for (int i = 0; i < bangChonMau.size(); i++) {
                window.draw(bangChonMau[i]);
            }
        }
        if (cuasochonmau == true && giai_doan == 2 && hoan_thanh_gd2 == false) {
            for (int i = 0; i < listMauDaChon.size(); i++) {
                window.draw(listMauDaChon[i]);
            }
        }
        window.draw(shadow_1);
        window.draw(shadow_2);
        window.draw(shadow_3);
        window.draw(shadow_4);
        window.draw(shadow_5);
        window.draw(shadow_6);
        for (auto& c : listChoose)
        {
            window.draw(c);
        }
        if (giai_doan == 1 || giai_doan == 2 || giai_doan == 3 || giai_doan == 4 || giai_doan == 5) {
            if (giai_doan > 1) {
                window.draw(arrow_back_2);
                window.draw(chon_lai_mau);
            }
            for (auto& c : listChoose_2)
            {
                window.draw(c);
            }
            if (giai_doan > 2) {
				window.draw(arrow_back);
                window.draw(chon_lai_thu_tu);
            }
            window.draw(text_gd3);
            window.draw(mui_ten);
            window.draw(mui_ten_2);
        }
        if (hoan_thanh_gd1 == true && giai_doan == 1) {
            window.draw(xac_nhan);
            window.draw(text_xac_nhan);
            window.draw(chon_lai);
            window.draw(text_chon_lai);
        }
        if (hoan_thanh_gd2 == true && giai_doan == 2) {
            window.draw(xac_nhan_2);
            window.draw(text_xac_nhan_2);
        }
        if (hoan_thanh_gd2 == true && giai_doan == 3) {
            window.draw(tu_chon);
            window.draw(text_tu_chon);
            window.draw(random);
            window.draw(text_random);
        }
        if (giai_doan == 4) {
            window.draw(start);
            window.draw(text_start);
            window.draw(start_icon);
            window.draw(repick);
            window.draw(repick_icon);
            window.draw(text_repick);
        }
        for (auto& c : danhsachbong) {
            window.draw(c);
        }
        if (done) {
            window.draw(text_done);
            if (am_thanh_done_bool == false) {
                done_am_thanh.play();
                am_thanh_done_bool = true;
            }
            window.draw(done_icon);
        }
        if (!done && ktra == true && giai_doan == 5) {
            window.draw(speed_display);
            window.draw(speed_up);
            window.draw(slow_down);
            window.draw(end);
        }
        if (done && giai_doan == 5) {
            window.draw(restart);
            window.draw(restart_icon);
            window.draw(text_restart);
            window.draw(repick);
            window.draw(repick_icon);
            window.draw(text_repick);
        }
        if (create == true && ktra == false && giai_doan == 4) {
            window.draw(pick_back);
            for (int i = 0; i < 3; i++) {
                window.draw(listMauDaChon[i]);
            }
        }
        window.draw(text_gd1);
        window.draw(text_gd2);
        window.draw(sosanh);
        window.draw(hoandoi);
        window.draw(line_1);
        window.draw(line_2);
        clock++;
        if (muted == false) {
			window.draw(non_mute);
		}
        else {
			window.draw(mute);
        }
        if (noti_int == 1) {
            noti_char.setString("This color is already\nselected");
            noti_char.setPosition({ 1450.0f, 150.0f });
            window.draw(noti_char);
        }
        else if (noti_int == 2) {
            noti_char.setString("Please select an\nalgorithm");
            noti_char.setPosition({ 1450.0f, 150.0f });
            window.draw(noti_char);
        }
        else if (noti_int == 3) {
            noti_char.setString("Please select 3 colors");
            noti_char.setPosition({ 1450.0f, 150.0f });
            window.draw(noti_char);
        }
        else if (noti_int == 4) {
            noti_char.setString("You have already\nmarked 2 colors");
            noti_char.setPosition({ 1450.0f, 150.0f });
            window.draw(noti_char);
        }
        else if (noti_int == 5) {
            noti_char.setString("You can't change order\nin this stage");
            noti_char.setPosition({ 1450.0f, 150.0f });
            window.draw(noti_char);
        }
        else if (noti_int == 6) {
            noti_char.setString("You can only create\nup to 50 balls");
            noti_char.setPosition({ 1450.0f, 150.0f });
            window.draw(noti_char);
        }
        else if (noti_int == 7) {
            noti_char.setString("You can't change colors\nin this stage");
            noti_char.setPosition({ 1450.0f, 150.0f });
            window.draw(noti_char);
        }
        else if (noti_int == 8) {
            noti_char.setString("You have reached the \nmaximum speed");
            noti_char.setPosition({ 1450.0f, 150.0f });
			window.draw(noti_char);
        }
        else if (noti_int == 9) {
            noti_char.setString("You have reached the \nminimum speed");
            noti_char.setPosition({ 1450.0f, 150.0f });
			window.draw(noti_char);
        }
        if (clock == 300) {
            clock = 0;
            noti_int = 0;
        }
        if (chon_mau == true && cuasochonmau == true) {
            for (int i = 0; i < bangChonMau.size(); i++) {
                window.draw(bangChonMau[i]);
            }
        }
        window.draw(logo);
        window.draw(noti);
        window.draw(deco);
		window.draw(deco_2);
        window.draw(exit);
		window.draw(order_icon);
        window.draw(color_icon);
        window.display();
    }
    return 0;
}