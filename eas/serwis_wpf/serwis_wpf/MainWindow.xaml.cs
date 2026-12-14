
using System;
using System.Collections.ObjectModel;
using System.Globalization;
using System.IO;
using System.Text;
using System.Windows;
using Microsoft.Win32;

namespace SerwisKomputerowyWPF
{
    // KLASA ZLECENIE
    public class Zlecenie
    {
        public string NumerZlecenia { get; set; }
        public string Klient { get; set; }
        public string ModelSprzetu { get; set; }
        public string OpisUsterki { get; set; }
        public string Priorytet { get; set; }
        public double KosztCalkowity { get; set; }

        public override string ToString()
        {
            return NumerZlecenia + " | " +
                   Klient + " | " +
                   ModelSprzetu + " | " +
                   KosztCalkowity.ToString("F2") + " zł";
        }
    }

    // KLASA GŁÓWNA OKNA
    public partial class MainWindow : Window
    {
        ObservableCollection<Zlecenie> listaZlecen =
            new ObservableCollection<Zlecenie>();

        int licznikZlecen = 1;

        public MainWindow()
        {
            InitializeComponent();

            lstZlecenia.ItemsSource = listaZlecen;
        }

        // ZMIANA PRIORYTETU
        private void sldPriorytet_ValueChanged(
            object sender,
            RoutedPropertyChangedEventArgs<double> e)
        {
            if (lblPriorytet == null)
                return;

            int priorytet = (int)sldPriorytet.Value;

            if (priorytet == 1)
                lblPriorytet.Content = "Standard (+0%)";

            else if (priorytet == 2)
                lblPriorytet.Content = "Pilny (+20%)";

            else if (priorytet == 3)
                lblPriorytet.Content = "Ekspres (+50%)";
        }

        // OBLICZANIE KOSZTU
        private double ObliczKoszt()
        {
            double koszt = 0;

            if (chkChlodzenie.IsChecked == true)
                koszt += 80;

            if (chkSystem.IsChecked == true)
                koszt += 120;

            if (chkDane.IsChecked == true)
                koszt += 200;

            if (chkDiagnostyka.IsChecked == true)
                koszt += 50;

            int priorytet = (int)sldPriorytet.Value;

            if (priorytet == 2)
                koszt *= 1.2;

            else if (priorytet == 3)
                koszt *= 1.5;

            if (rbFirma.IsChecked == true)
                koszt *= 0.9;

            return koszt;
        }

        // PRZYCISK OBLICZ KOSZT
        private void ObliczKoszt_Click(
            object sender, RoutedEventArgs e)
        {
            double koszt = ObliczKoszt();

            lblKoszt.Content = koszt.ToString(
                "F2",
                CultureInfo.GetCultureInfo("pl-PL")) + " zł";
        }

        // WALIDACJA
        private bool SprawdzDane()
        {
            if (string.IsNullOrWhiteSpace(txtKlient.Text))
            {
                MessageBox.Show(
                    "Podaj dane klienta!",
                    "Błąd",
                    MessageBoxButton.OK,
                    MessageBoxImage.Warning);

                txtKlient.Focus();
                return false;
            }

            if (string.IsNullOrWhiteSpace(txtModel.Text))
            {
                MessageBox.Show(
                    "Podaj model sprzętu!",
                    "Błąd",
                    MessageBoxButton.OK,
                    MessageBoxImage.Warning);

                txtModel.Focus();
                return false;
            }

            if (chkChlodzenie.IsChecked != true &&
                chkSystem.IsChecked != true &&
                chkDane.IsChecked != true &&
                chkDiagnostyka.IsChecked != true)
            {
                MessageBox.Show(
                    "Wybierz przynajmniej jedną usługę!",
                    "Błąd",
                    MessageBoxButton.OK,
                    MessageBoxImage.Warning);

                return false;
            }

            return true;
        }

        // ZATWIERDZANIE ZLECENIA
        private void ZatwierdzZlecenie_Click(
            object sender, RoutedEventArgs e)
        {
            if (!SprawdzDane())
                return;

            double koszt = ObliczKoszt();

            int numerPriorytetu = (int)sldPriorytet.Value;

            string priorytet = "";

            if (numerPriorytetu == 1)
                priorytet = "Standard";

            else if (numerPriorytetu == 2)
                priorytet = "Pilny";

            else if (numerPriorytetu == 3)
                priorytet = "Ekspres";

            string numer = "ZLEC/2026/" +
                           licznikZlecen.ToString("D3");

            Zlecenie z = new Zlecenie
            {
                NumerZlecenia = numer,
                Klient = txtKlient.Text.Trim(),
                ModelSprzetu = txtModel.Text.Trim(),
                OpisUsterki = txtUsterka.Text.Trim(),
                Priorytet = priorytet,
                KosztCalkowity = koszt
            };

            listaZlecen.Add(z);

            licznikZlecen++;

            MessageBox.Show(
                "Zlecenie zostało przyjęte!\n\n" +
                "Numer: " + numer +
                "\nKoszt: " + koszt.ToString(
                    "F2",
                    CultureInfo.GetCultureInfo("pl-PL")) + " zł",
                "Sukces",
                MessageBoxButton.OK,
                MessageBoxImage.Information);

            WyczyscFormularz();
        }

        // CZYSZCZENIE FORMULARZA
        private void WyczyscFormularz()
        {
            txtKlient.Clear();
            txtModel.Clear();
            txtUsterka.Clear();

            rbPrywatny.IsChecked = true;

            chkChlodzenie.IsChecked = false;
            chkSystem.IsChecked = false;
            chkDane.IsChecked = false;
            chkDiagnostyka.IsChecked = false;

            sldPriorytet.Value = 1;

            lblKoszt.Content = "0,00 zł";
        }

        // EKSPORT RAPORTU
        private void EksportujRaport_Click(
            object sender, RoutedEventArgs e)
        {
            if (listaZlecen.Count == 0)
            {
                MessageBox.Show(
                    "Brak zleceń do zapisania!",
                    "Informacja",
                    MessageBoxButton.OK,
                    MessageBoxImage.Warning);

                return;
            }

            string sciezka = @"C:\Raporty\a.txt";

            try
            {
                // Utworzenie folderu, jeśli nie istnieje
                string folder = Path.GetDirectoryName(sciezka);

                Directory.CreateDirectory(folder);

                using (StreamWriter plik =
                    new StreamWriter(sciezka, false, Encoding.UTF8))
                {
                    foreach (Zlecenie z in listaZlecen)
                    {
                        plik.WriteLine(
                            z.NumerZlecenia + " | " +
                            z.Klient + " | " +
                            z.ModelSprzetu + " | " +
                            z.OpisUsterki + " | " +
                            z.Priorytet + " | " +
                            z.KosztCalkowity.ToString(
                                "F2",
                                CultureInfo.GetCultureInfo("pl-PL"))
                            + " zł");
                    }
                }

                MessageBox.Show(
                    "Raport został zapisany!\n\n" + sciezka,
                    "Sukces",
                    MessageBoxButton.OK,
                    MessageBoxImage.Information);
            }
            catch (Exception ex)
            {
                MessageBox.Show(
                    "Błąd zapisu: " + ex.Message,
                    "Błąd",
                    MessageBoxButton.OK,
                    MessageBoxImage.Error);
            }
        }
    }
}
