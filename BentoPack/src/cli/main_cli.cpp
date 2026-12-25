/**
 * Copyright (c) 2026 Vincent LECOQ
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <QGuiApplication>
#include <QImageReader>
#include <QTextStream>
#include <QJsonDocument>
#include "config/appconfig.h"
#include "localizationmanager.h"
#include "cli/cliparser.h"
#include "generated/version.h"

int main(int argc, char *argv[])
{
    // Default to offscreen platform for headless environments if not explicitly specified
    if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM")) {
        qputenv("QT_QPA_PLATFORM", "offscreen");
    }

    QGuiApplication app(argc, argv);
    // Allow loading 8K/16K sprite atlases (16K RGBA32 = 1 GiB) while keeping a bomb guard
    QImageReader::setAllocationLimit(2048);
    QCoreApplication::setOrganizationName(QStringLiteral("BentoPack"));
    QCoreApplication::setApplicationName(QStringLiteral("BentoPackCli"));
    QCoreApplication::setApplicationVersion(QStringLiteral(PROJECT_VERSION));

    // Initialize core configuration and localization
    AppConfig::instance().load();
    LocalizationManager::instance().init();

    BentoPackCli::CliParser parser;
    BentoPackCli::CliResult result = parser.parseAndExecute(app.arguments());

    // Machine-readable JSON output
    if (parser.isJsonOutput()) {
        QJsonDocument doc(result.json);
        QTextStream(stdout) << doc.toJson(QJsonDocument::Indented);
    } else if (!parser.isQuiet() && !result.message.isEmpty()) {
        if (result.exitCode == BentoPackCli::ExitSuccess) {
            QTextStream(stdout) << result.message << "\n";
        } else {
            QTextStream(stderr) << "Error: " << result.message << "\n";
        }
    }

    return result.exitCode;
}
