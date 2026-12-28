/**
 * @file esp_fs_init.ino
 * @author Vladimir Shatalov (valesh-soft@yandex.ru)
 * 
 * @brief Пример использования библиотеки - инициализация и последующее 
 *        использование файловой системы esp32 и esp8266.
 * 
 *        Экземпляр файловой системы устанавливается библиотекой - ESP_FILESYSTEM.
 *        После инициализации его можно использовать в обычном порядке:
 *        для открытия, создания, поиска, удаления файлов и т.д.
 * 
 * @version 1.1
 * @date 26.12.2026
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include <shESPFSinit.h>

shESPFSinit esp_fs;

void setup()
{
  Serial.begin(115200);
  Serial.println();

  // инициализация файловой системы; для esp32 после первичного форматирования
  // будет выполнена автоматическая перезагрузка (уберите параметр true, если
  // автоматическая перезагрузка не нужна); для esp8266 перезагрузка не будет
  // выполняться в любом случае
  if (esp_fs.init(true))
  {
    // получаем имя файла-метки с названием файловой системы (по умолчанию это файл "/fs")
    String labelFileName = esp_fs.getLabelFileName();
    Serial.print(F("Label file name: "));
    Serial.println(labelFileName);

    // открываем файл с меткой файловой системы
    File file = ESP_FILESYSTEM.open(labelFileName, FILE_READ);
    if (file)
    {
      // и считываем его содержимое
      Serial.print(F("The contents of the file-label: "));
      Serial.println(file.readString());
      file.close();
    }
    else
    {
      Serial.println(F("The file-label could not be opened"));
    }
  }
}

void loop() {}