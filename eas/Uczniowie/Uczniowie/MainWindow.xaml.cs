using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Windows;
using System.Windows.Controls;

namespace SzkolaWPF
{
    public class Uczen
    {
        public string Imie { get; set; }
        public string Nazwisko { get; set; }
        public string Klasa { get; set; }
        public int Numer { get; set; }

        public Uczen(string imie, string nazwisko, string klasa, int numer)
        {
            Imie = imie;
            Nazwisko = nazwisko;
            Klasa = klasa;
            Numer = numer;
        }
    }

    public class Grupa
    {
        public string Nazwa;
        public List<Uczen> Uczniowie = new List<Uczen>();

        public Grupa(string nazwa)
        {
            Nazwa = nazwa;
        }
    }

    public class Szkola
    {
        public List<Grupa> Grupy = new List<Grupa>();


        public void Wczytaj(string sciezka)
        {
            Grupy.Clear();

            string[] linie = File.ReadAllLines(sciezka);

            foreach (string linia in linie)
            {
                string[] dane = linia.Split(
                    new char[] { ' ', '\t' },
                    StringSplitOptions.RemoveEmptyEntries
                );

                if (dane.Length != 4)
                    continue;

                Uczen u = new Uczen(
                    dane[0],
                    dane[1],
                    dane[2],
                    int.Parse(dane[3])
                );

                Grupa grupa = Grupy.FirstOrDefault(g => g.Nazwa == u.Klasa);

                if (grupa == null)
                {
                    grupa = new Grupa(u.Klasa);
                    Grupy.Add(grupa);
                }

                grupa.Uczniowie.Add(u);
            }
        }

        public void Sortuj()
        {
            foreach (Grupa grupa in Grupy)
            {
                grupa.Uczniowie = grupa.Uczniowie
                    .OrderBy(u => u.Nazwisko)
                    .ToList();
            }

            Grupy = Grupy.OrderBy(g => g.Nazwa).ToList();
        }

        public List<Uczen> PobierzUczniow()
        {
            List<Uczen> lista = new List<Uczen>();

            foreach (Grupa grupa in Grupy)
            {
                foreach (Uczen u in grupa.Uczniowie)
                {
                    lista.Add(u);
                }
            }

            return lista;
        }

    }

    public partial class MainWindow : Window
    {
        Szkola szkola = new Szkola();

        public MainWindow()
        {
            InitializeComponent();

            try
            {
                string sciezka = System.IO.Path.Combine(
                    AppDomain.CurrentDomain.BaseDirectory,
                    "a.txt"
                );

                szkola.Wczytaj(sciezka);

                WyswietlGrupy();
            }
            catch (Exception ex)
            {
                MessageBox.Show(ex.Message);
            }
        }

        private void WyswietlGrupy()
        {
            zakladki.Items.Clear();

            foreach (Grupa grupa in szkola.Grupy)
            {
                TabItem zakladka = new TabItem();
                zakladka.Header = grupa.Nazwa;

                DataGrid tabela = new DataGrid();

                tabela.AutoGenerateColumns = true;
                tabela.IsReadOnly = true;
                tabela.Margin = new Thickness(5);

                tabela.ItemsSource = null;
                tabela.ItemsSource = grupa.Uczniowie;

                zakladka.Content = tabela;

                zakladki.Items.Add(zakladka);
            }
        }

        private void Sortuj_Click(object sender, RoutedEventArgs e)
        {
            szkola.Sortuj();

            WyswietlGrupy();
        }
    }



}