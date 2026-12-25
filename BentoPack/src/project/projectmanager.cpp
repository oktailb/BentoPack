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

#include "include/project/projectmanager.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QDir>
#include <QFileInfo>
#include <QDateTime>
#include <QImage>
#include <QImageReader>
#include <QImageWriter>
#include <QBuffer>
#include <QDebug>
#include <algorithm>
#include "packer/vramtexturecompressor.h"

static QString materialMapKey(MaterialMapType type)
{
    switch (type) {
    case MaterialMapType::Normal:   return QStringLiteral("normal");
    case MaterialMapType::Emissive: return QStringLiteral("emissive");
    case MaterialMapType::Specular: return QStringLiteral("specular");
    case MaterialMapType::Albedo:
    default:                        return QString();
    }
}

static const MaterialMapType kAuxiliaryMapTypes[] = {
    MaterialMapType::Normal,
    MaterialMapType::Emissive,
    MaterialMapType::Specular
};

QByteArray ProjectManager::serializeDocumentToJson(const SpriteDocument &doc,
                                                    const QString &relativeAtlasPath,
                                                    double zoomFactor,
                                                    const QPointF &panOffset,
                                                    bool externalizeCels)
{
    QJsonObject root;
    root[QStringLiteral("format")] = QStringLiteral("BentoPackProject");
    root[QStringLiteral("version")] = QStringLiteral("1.0");
    root[QStringLiteral("generator")] = QStringLiteral("BentoPack");
    root[QStringLiteral("name")] = doc.projectName().isEmpty() ? QStringLiteral("New Project") : doc.projectName();
    root[QStringLiteral("timestamp")] = QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs);

    // Atlas information
    QJsonObject atlasObj;
    atlasObj[QStringLiteral("file")] = relativeAtlasPath;
    atlasObj[QStringLiteral("width")] = doc.atlas().width();
    atlasObj[QStringLiteral("height")] = doc.atlas().height();
    root[QStringLiteral("atlas")] = atlasObj;

    // View state
    QJsonObject viewObj;
    viewObj[QStringLiteral("zoomFactor")] = zoomFactor;
    viewObj[QStringLiteral("panX")] = panOffset.x();
    viewObj[QStringLiteral("panY")] = panOffset.y();
    root[QStringLiteral("viewState")] = viewObj;

    // Slices / Bounding boxes
    QJsonArray boxesArray;
    const QList<SpriteBox> &boxes = doc.boxes();
    for (int i = 0; i < boxes.size(); ++i) {
        const SpriteBox &b = boxes.at(i);
        QJsonObject bObj;
        bObj[QStringLiteral("index")] = b.index;
        bObj[QStringLiteral("selected")] = b.selected;
        bObj[QStringLiteral("groupId")] = b.groupId;

        QJsonObject rObj;
        rObj[QStringLiteral("x")] = b.rect.x();
        rObj[QStringLiteral("y")] = b.rect.y();
        rObj[QStringLiteral("w")] = b.rect.width();
        rObj[QStringLiteral("h")] = b.rect.height();
        bObj[QStringLiteral("rect")] = rObj;

        QJsonObject pObj;
        pObj[QStringLiteral("x")] = b.effectivePivot().x();
        pObj[QStringLiteral("y")] = b.effectivePivot().y();
        pObj[QStringLiteral("custom")] = b.hasCustomPivot;
        bObj[QStringLiteral("pivot")] = pObj;

        if (!b.overlappingBoxes.isEmpty()) {
            QJsonArray ovArray;
            for (int ov : b.overlappingBoxes) {
                ovArray.append(ov);
            }
            bObj[QStringLiteral("overlapping")] = ovArray;
        }

        if (b.hasPolygonMesh) {
            bObj[QStringLiteral("hasPolygonMesh")] = true;
            QJsonArray polyArray;
            for (const QPointF &pt : b.polygon) {
                polyArray.append(pt.x());
                polyArray.append(pt.y());
            }
            bObj[QStringLiteral("polygon")] = polyArray;

            QJsonArray vertArray;
            for (const QPointF &pt : b.vertices) {
                vertArray.append(pt.x());
                vertArray.append(pt.y());
            }
            bObj[QStringLiteral("vertices")] = vertArray;

            QJsonArray triArray;
            for (int t : b.triangles) {
                triArray.append(t);
            }
            bObj[QStringLiteral("triangles")] = triArray;
        }

        if (!b.vertexWeights.isEmpty()) {
            QJsonArray weightArray;
            for (float w : b.vertexWeights) {
                weightArray.append(static_cast<double>(w));
            }
            bObj[QStringLiteral("vertexWeights")] = weightArray;
        }

        if (!b.sockets.isEmpty()) {
            QJsonObject sockObj;
            for (auto sIt = b.sockets.constBegin(); sIt != b.sockets.constEnd(); ++sIt) {
                QJsonObject ptObj;
                ptObj[QStringLiteral("x")] = sIt.value().x();
                ptObj[QStringLiteral("y")] = sIt.value().y();
                sockObj[sIt.key()] = ptObj;
            }
            bObj[QStringLiteral("sockets")] = sockObj;
        }

        boxesArray.append(bObj);
    }
    root[QStringLiteral("boxes")] = boxesArray;

    // Animations
    QJsonArray animsArray;
    const auto &anims = doc.animations();
    for (auto it = anims.constBegin(); it != anims.constEnd(); ++it) {
        const SpriteAnimation &anim = it.value();
        QJsonObject aObj;
        aObj[QStringLiteral("name")] = anim.name;
        aObj[QStringLiteral("fps")] = anim.fps;
        aObj[QStringLiteral("loop")] = anim.loop;
        QString loopModeStr;
        switch (anim.loopMode) {
            case SpriteAnimation::Once: loopModeStr = QStringLiteral("once"); break;
            case SpriteAnimation::PingPong: loopModeStr = QStringLiteral("pingpong"); break;
            case SpriteAnimation::Loop:
            default: loopModeStr = QStringLiteral("loop"); break;
        }
        aObj[QStringLiteral("loop_mode")] = loopModeStr;

        QJsonArray fArray;
        for (int frameIdx : anim.frameIndices) {
            fArray.append(frameIdx);
        }
        aObj[QStringLiteral("frames")] = fArray;

        animsArray.append(aObj);
    }
    root[QStringLiteral("animations")] = animsArray;

    // Layers
    QJsonArray layersArray;
    for (const SpriteLayer &layer : doc.layers()) {
        QJsonObject lObj;
        lObj[QStringLiteral("id")] = layer.id;
        lObj[QStringLiteral("name")] = layer.name;
        lObj[QStringLiteral("visible")] = layer.visible;
        lObj[QStringLiteral("locked")] = layer.locked;
        lObj[QStringLiteral("opacity")] = layer.opacity;
        lObj[QStringLiteral("z_order")] = layer.zOrder;
        lObj[QStringLiteral("type")] = layer.type;
        lObj[QStringLiteral("child_level")] = layer.childLevel;
        lObj[QStringLiteral("blend_mode")] = layer.blendMode;
        layersArray.append(lObj);
    }
    root[QStringLiteral("layers")] = layersArray;

    // Frame Cels
    QJsonArray frameCelsArray;
    for (int f = 0; f < doc.frameCount(); ++f) {
        const auto &cels = doc.frameCels(f);
        if (!cels.isEmpty()) {
            QJsonObject frameCelObj;
            frameCelObj[QStringLiteral("frame")] = f;
            QJsonArray celsArr;
            for (int cIdx = 0; cIdx < cels.size(); ++cIdx) {
                const SpriteCel &cel = cels.at(cIdx);
                QJsonObject cObj;
                cObj[QStringLiteral("layer_index")] = cel.layerIndex;
                cObj[QStringLiteral("layer_id")] = cel.layerId;
                cObj[QStringLiteral("x")] = cel.x;
                cObj[QStringLiteral("y")] = cel.y;
                cObj[QStringLiteral("opacity")] = cel.opacity;
                if (!cel.image.isNull()) {
                    if (externalizeCels) {
                        cObj[QStringLiteral("image_file")] = QStringLiteral("assets/cels/f%1_c%2.png").arg(f).arg(cIdx);
                    } else {
                        QBuffer buf;
                        buf.open(QIODevice::WriteOnly);
                        cel.image.save(&buf, "PNG");
                        cObj[QStringLiteral("image_data")] = QString::fromLatin1(buf.data().toBase64());
                    }
                }
                celsArr.append(cObj);
            }
            frameCelObj[QStringLiteral("cels")] = celsArr;
            frameCelsArray.append(frameCelObj);
        }
    }
    root[QStringLiteral("frame_cels")] = frameCelsArray;

    // Skin Profiles
    QJsonArray skinsArray;
    for (const SkinProfile &skin : doc.skinProfiles()) {
        QJsonObject sObj;
        sObj[QStringLiteral("id")] = skin.id;
        sObj[QStringLiteral("name")] = skin.name;
        QJsonArray activeLayers;
        for (const QString &lid : skin.activeLayerIds) {
            activeLayers.append(lid);
        }
        sObj[QStringLiteral("active_layers")] = activeLayers;
        skinsArray.append(sObj);
    }
    root[QStringLiteral("skin_profiles")] = skinsArray;

    // M21 Auxiliary Material Maps (explicitly stored frames; files written by saveProjectToSessionDir)
    QJsonObject auxMapsObj;
    for (MaterialMapType type : kAuxiliaryMapTypes) {
        const QList<QImage> auxFrames = doc.auxiliaryFrames(type);
        if (auxFrames.isEmpty()) {
            continue;
        }
        const QString key = materialMapKey(type);
        QJsonArray pathsArr;
        for (int i = 0; i < auxFrames.size(); ++i) {
            if (!auxFrames.at(i).isNull()) {
                pathsArr.append(QStringLiteral("assets/material_maps/%1/frame_%2.png").arg(key).arg(i));
            } else {
                pathsArr.append(QString());
            }
        }
        auxMapsObj[key] = pathsArr;
    }
    if (!auxMapsObj.isEmpty()) {
        root[QStringLiteral("auxiliary_maps")] = auxMapsObj;
    }

    QJsonDocument jsonDoc(root);
    return jsonDoc.toJson(QJsonDocument::Indented);
}

static bool resolveSafeSessionAssetPath(const QString &sessionDir,
                                        const QString &rawRelativePath,
                                        QString &outFullPath)
{
    if (sessionDir.isEmpty() || rawRelativePath.isEmpty()) {
        return false;
    }
    if (rawRelativePath.contains(QLatin1Char('\0'))) {
        return false;
    }

    QString rel = rawRelativePath;
    rel.replace(QLatin1Char('\\'), QLatin1Char('/'));

    if (rel.startsWith(QLatin1Char('/')) || QDir::isAbsolutePath(rel)) {
        return false;
    }
    if (rel.size() >= 2 && rel[0].isLetter() && rel[1] == QLatin1Char(':')) {
        return false;
    }

    const QStringList parts = rel.split(QLatin1Char('/'), Qt::SkipEmptyParts);
    if (parts.isEmpty()) {
        return false;
    }
    for (const QString &part : parts) {
        if (part == QLatin1String("..")) {
            return false;
        }
    }

    const QString cleanRel = parts.join(QLatin1Char('/'));
    const QString baseAbs = QDir::cleanPath(QDir(sessionDir).absolutePath());
    const QString candidate = QDir::cleanPath(QDir(baseAbs).filePath(cleanRel));
    const QString basePrefix = baseAbs.endsWith(QLatin1Char('/')) ? baseAbs : (baseAbs + QLatin1Char('/'));
    if (!candidate.startsWith(basePrefix)) {
        return false;
    }

    const QString baseCanonical = QDir(sessionDir).canonicalPath();
    if (!baseCanonical.isEmpty() && QFileInfo::exists(candidate)) {
        const QString candCanonical = QFileInfo(candidate).canonicalFilePath();
        const QString canonPrefix = baseCanonical.endsWith(QLatin1Char('/')) ? baseCanonical : (baseCanonical + QLatin1Char('/'));
        if (candCanonical.isEmpty() || !candCanonical.startsWith(canonPrefix)) {
            return false;
        }
    }

    outFullPath = candidate;
    return true;
}

bool ProjectManager::deserializeJsonToDocument(const QByteArray &jsonData,
                                              SpriteDocument &outDoc,
                                              const QString &sessionDir,
                                              double *outZoomFactor,
                                              QPointF *outPanOffset,
                                              QString *errorMsg)
{
    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);
    if (jsonDoc.isNull() || !jsonDoc.isObject()) {
        if (errorMsg) *errorMsg = QStringLiteral("JSON Parse Error: ") + parseError.errorString();
        return false;
    }

    QJsonObject root = jsonDoc.object();

    // Verify format signature
    QString format = root.value(QStringLiteral("format")).toString();
    if (format != QStringLiteral("BentoPackProject")) {
        // Fallback: accept if it contains "boxes" and "atlas"
        if (!root.contains(QStringLiteral("boxes")) && !root.contains(QStringLiteral("atlas"))) {
            if (errorMsg) *errorMsg = QStringLiteral("Invalid project format signature.");
            return false;
        }
    }

    // View state
    if (root.contains(QStringLiteral("viewState"))) {
        QJsonObject viewObj = root.value(QStringLiteral("viewState")).toObject();
        if (outZoomFactor) {
            *outZoomFactor = viewObj.value(QStringLiteral("zoomFactor")).toDouble(1.0);
        }
        if (outPanOffset) {
            *outPanOffset = QPointF(viewObj.value(QStringLiteral("panX")).toDouble(0.0),
                                   viewObj.value(QStringLiteral("panY")).toDouble(0.0));
        }
    }

    // Clear document
    outDoc.clear();

    // Load Atlas
    QJsonObject atlasObj = root.value(QStringLiteral("atlas")).toObject();
    QString relativeAtlasFile = atlasObj.value(QStringLiteral("file")).toString(QStringLiteral("assets/atlas.png"));
    QImage atlasImage;

    if (!relativeAtlasFile.isEmpty()) {
        QString fullAtlasPath;
        if (!resolveSafeSessionAssetPath(sessionDir, relativeAtlasFile, fullAtlasPath)) {
            qWarning() << "[BentoPack] Rejected unsafe atlas path in project.json:" << relativeAtlasFile;
            if (errorMsg) {
                *errorMsg = QObject::tr("Unsafe atlas path in project file: %1").arg(relativeAtlasFile);
            }
            return false;
        }
        if (QFile::exists(fullAtlasPath)) {
            QString loadErr;
            atlasImage = VramTextureCompressor::loadAtlasImage(fullAtlasPath, &loadErr);
            if (!atlasImage.isNull()) {
                outDoc.setAtlas(atlasImage);
            } else {
                qWarning() << "[BentoPack] Failed to load project atlas:" << fullAtlasPath << loadErr;
                if (errorMsg) {
                    *errorMsg = loadErr.isEmpty()
                        ? QObject::tr("Failed to decode project atlas: %1").arg(relativeAtlasFile)
                        : loadErr;
                }
                return false;
            }
        } else if (relativeAtlasFile.startsWith(QStringLiteral("assets/"))) {
            qWarning() << "[BentoPack] Project atlas referenced in project.json not found on disk:" << fullAtlasPath;
            if (errorMsg) {
                *errorMsg = QObject::tr("Project atlas image file not found in session: %1").arg(relativeAtlasFile);
            }
            return false;
        }
    }

    // Reconstruct Boxes and Frames
    QJsonArray boxesArray = root.value(QStringLiteral("boxes")).toArray();
    QList<SpriteBox> boxes;
    QList<QImage> frames;
    boxes.reserve(boxesArray.size());
    frames.reserve(boxesArray.size());

    for (int i = 0; i < boxesArray.size(); ++i) {
        QJsonObject bObj = boxesArray.at(i).toObject();
        QJsonObject rObj = bObj.value(QStringLiteral("rect")).toObject();

        QRect rect(
            rObj.value(QStringLiteral("x")).toInt(0),
            rObj.value(QStringLiteral("y")).toInt(0),
            rObj.value(QStringLiteral("w")).toInt(0),
            rObj.value(QStringLiteral("h")).toInt(0)
        );

        SpriteBox box;
        box.rect = rect;
        box.index = bObj.value(QStringLiteral("index")).toInt(i);
        box.selected = bObj.value(QStringLiteral("selected")).toBool(false);
        box.groupId = bObj.value(QStringLiteral("groupId")).toInt(0);

        if (bObj.contains(QStringLiteral("overlapping"))) {
            QJsonArray ovArray = bObj.value(QStringLiteral("overlapping")).toArray();
            for (const QJsonValue &v : ovArray) {
                box.overlappingBoxes.append(v.toInt());
            }
        }

        if (bObj.contains(QStringLiteral("pivot"))) {
            QJsonObject pObj = bObj.value(QStringLiteral("pivot")).toObject();
            box.pivot = QPoint(pObj.value(QStringLiteral("x")).toInt(rect.width() / 2),
                               pObj.value(QStringLiteral("y")).toInt(rect.height()));
            box.hasCustomPivot = pObj.value(QStringLiteral("custom")).toBool(false);
        } else {
            box.pivot = QPoint(rect.width() / 2, rect.height());
            box.hasCustomPivot = false;
        }

        if (bObj.value(QStringLiteral("hasPolygonMesh")).toBool(false)) {
            box.hasPolygonMesh = true;
            QJsonArray polyArray = bObj.value(QStringLiteral("polygon")).toArray();
            for (int pIdx = 0; pIdx + 1 < polyArray.size(); pIdx += 2) {
                box.polygon.append(QPointF(polyArray[pIdx].toDouble(), polyArray[pIdx + 1].toDouble()));
            }
            if (bObj.contains(QStringLiteral("vertices"))) {
                QJsonArray vertArray = bObj.value(QStringLiteral("vertices")).toArray();
                for (int vIdx = 0; vIdx + 1 < vertArray.size(); vIdx += 2) {
                    box.vertices.append(QPointF(vertArray[vIdx].toDouble(), vertArray[vIdx + 1].toDouble()));
                }
            } else {
                box.vertices = box.polygon.toList();
                if (box.vertices.size() >= 4 && box.vertices.first() == box.vertices.last()) {
                    box.vertices.removeLast();
                }
            }

            QJsonArray triArray = bObj.value(QStringLiteral("triangles")).toArray();
            for (const QJsonValue &v : triArray) {
                box.triangles.append(v.toInt());
            }
        }

        if (bObj.contains(QStringLiteral("vertexWeights"))) {
            QJsonArray weightArray = bObj.value(QStringLiteral("vertexWeights")).toArray();
            for (const QJsonValue &v : weightArray) {
                box.vertexWeights.append(static_cast<float>(v.toDouble()));
            }
        }

        if (bObj.contains(QStringLiteral("sockets"))) {
            QJsonObject sockObj = bObj.value(QStringLiteral("sockets")).toObject();
            for (auto sIt = sockObj.constBegin(); sIt != sockObj.constEnd(); ++sIt) {
                QJsonObject ptObj = sIt.value().toObject();
                box.sockets[sIt.key()] = QPointF(ptObj.value(QStringLiteral("x")).toDouble(),
                                                 ptObj.value(QStringLiteral("y")).toDouble());
            }
        }

        boxes.append(box);

        // Crop frame from atlas if available
        if (!atlasImage.isNull() && rect.isValid()) {
            QRect intersect = rect.intersected(atlasImage.rect());
            if (intersect.isValid() && !intersect.isEmpty()) {
                frames.append(atlasImage.copy(intersect));
            } else {
                frames.append(QImage());
            }
        } else {
            frames.append(QImage());
        }
    }

    outDoc.setFrames(frames, boxes);

    // Reconstruct Animations
    QJsonArray animsArray = root.value(QStringLiteral("animations")).toArray();
    for (int i = 0; i < animsArray.size(); ++i) {
        QJsonObject aObj = animsArray.at(i).toObject();
        QString name = aObj.value(QStringLiteral("name")).toString();
        int fps = aObj.value(QStringLiteral("fps")).toInt(12);
        bool loop = aObj.value(QStringLiteral("loop")).toBool(true);
        QString loopModeStr = aObj.value(QStringLiteral("loop_mode")).toString();
        SpriteAnimation::LoopMode loopMode = SpriteAnimation::Loop;
        if (loopModeStr == QLatin1String("once")) {
            loopMode = SpriteAnimation::Once;
        } else if (loopModeStr == QLatin1String("pingpong")) {
            loopMode = SpriteAnimation::PingPong;
        } else if (!loopModeStr.isEmpty()) {
            loopMode = SpriteAnimation::Loop;
        } else {
            loopMode = loop ? SpriteAnimation::Loop : SpriteAnimation::Once;
        }

        QList<int> frameIndices;
        QJsonArray fArray = aObj.value(QStringLiteral("frames")).toArray();
        for (const QJsonValue &v : fArray) {
            frameIndices.append(v.toInt());
        }

        if (!name.isEmpty()) {
            outDoc.setAnimation(name, frameIndices, fps, (loopMode == SpriteAnimation::Loop), loopMode);
        }
    }

    // Layers
    QJsonArray layersArray = root.value(QStringLiteral("layers")).toArray();
    QList<SpriteLayer> layers;
    for (const QJsonValue &v : layersArray) {
        QJsonObject lObj = v.toObject();
        SpriteLayer layer;
        layer.id = lObj.value(QStringLiteral("id")).toString();
        layer.name = lObj.value(QStringLiteral("name")).toString();
        layer.visible = lObj.value(QStringLiteral("visible")).toBool(true);
        layer.locked = lObj.value(QStringLiteral("locked")).toBool(false);
        layer.opacity = lObj.value(QStringLiteral("opacity")).toInt(255);
        layer.zOrder = lObj.value(QStringLiteral("z_order")).toInt(0);
        layer.type = static_cast<SpriteLayer::LayerType>(lObj.value(QStringLiteral("type")).toInt(0));
        layer.childLevel = lObj.value(QStringLiteral("child_level")).toInt(0);
        layer.blendMode = static_cast<QPainter::CompositionMode>(lObj.value(QStringLiteral("blend_mode")).toInt(0));
        layers.append(layer);
    }
    if (!layers.isEmpty()) {
        outDoc.setLayers(layers);
    }

    // Frame Cels
    QJsonArray frameCelsArray = root.value(QStringLiteral("frame_cels")).toArray();
    for (const QJsonValue &fv : frameCelsArray) {
        QJsonObject frameCelObj = fv.toObject();
        int frameIdx = frameCelObj.value(QStringLiteral("frame")).toInt(-1);
        if (frameIdx >= 0 && frameIdx < outDoc.frameCount()) {
            QJsonArray celsArr = frameCelObj.value(QStringLiteral("cels")).toArray();
            QList<SpriteCel> cels;
            for (const QJsonValue &cv : celsArr) {
                QJsonObject cObj = cv.toObject();
                SpriteCel cel;
                cel.layerIndex = cObj.value(QStringLiteral("layer_index")).toInt(0);
                cel.layerId = cObj.value(QStringLiteral("layer_id")).toString();
                cel.x = cObj.value(QStringLiteral("x")).toInt(0);
                cel.y = cObj.value(QStringLiteral("y")).toInt(0);
                cel.opacity = cObj.value(QStringLiteral("opacity")).toInt(255);
                const QString imgFile = cObj.value(QStringLiteral("image_file")).toString();
                if (!imgFile.isEmpty()) {
                    QString fullCelPath;
                    if (!resolveSafeSessionAssetPath(sessionDir, imgFile, fullCelPath)) {
                        qWarning() << "[BentoPack] Rejected unsafe cel image path in project.json:" << imgFile;
                        if (errorMsg) {
                            *errorMsg = QObject::tr("Unsafe atlas path in project file: %1").arg(imgFile);
                        }
                        return false;
                    }
                    if (QFile::exists(fullCelPath)) {
                        cel.image.load(fullCelPath, "PNG");
                    }
                } else {
                    // Legacy fallback: Base64 PNG embedded directly in project.json
                    QString imgData = cObj.value(QStringLiteral("image_data")).toString();
                    if (!imgData.isEmpty()) {
                        QByteArray raw = QByteArray::fromBase64(imgData.toLatin1());
                        cel.image.loadFromData(raw, "PNG");
                    }
                }
                cels.append(cel);
            }
            outDoc.setFrameCels(frameIdx, cels);
        }
    }

    // Skin Profiles
    QJsonArray skinsArray = root.value(QStringLiteral("skin_profiles")).toArray();
    QMap<QString, SkinProfile> skinProfiles;
    for (const QJsonValue &sv : skinsArray) {
        QJsonObject sObj = sv.toObject();
        SkinProfile skin;
        skin.id = sObj.value(QStringLiteral("id")).toString();
        skin.name = sObj.value(QStringLiteral("name")).toString();
        QJsonArray activeLayers = sObj.value(QStringLiteral("active_layers")).toArray();
        for (const QJsonValue &lv : activeLayers) {
            skin.activeLayerIds.append(lv.toString());
        }
        skinProfiles.insert(skin.id, skin);
    }
    if (!skinProfiles.isEmpty()) {
        outDoc.setSkinProfiles(skinProfiles);
    }

    // M21 Auxiliary Material Maps
    if (root.contains(QStringLiteral("auxiliary_maps"))) {
        const QJsonObject auxMapsObj = root.value(QStringLiteral("auxiliary_maps")).toObject();
        for (MaterialMapType type : kAuxiliaryMapTypes) {
            const QString key = materialMapKey(type);
            if (!auxMapsObj.contains(key)) {
                continue;
            }
            const QJsonArray pathsArr = auxMapsObj.value(key).toArray();
            QList<QImage> auxFrames;
            auxFrames.reserve(pathsArr.size());
            bool anyLoaded = false;
            for (const QJsonValue &pv : pathsArr) {
                const QString relPath = pv.toString();
                if (relPath.isEmpty()) {
                    auxFrames.append(QImage());
                    continue;
                }
                QString fullPath;
                if (!resolveSafeSessionAssetPath(sessionDir, relPath, fullPath)) {
                    qWarning() << "[BentoPack] Rejected unsafe auxiliary map path in project.json:" << relPath;
                    if (errorMsg) {
                        *errorMsg = QObject::tr("Unsafe atlas path in project file: %1").arg(relPath);
                    }
                    return false;
                }
                if (QFile::exists(fullPath)) {
                    QImage img(fullPath);
                    if (!img.isNull()) {
                        auxFrames.append(img.convertToFormat(QImage::Format_ARGB32));
                        anyLoaded = true;
                    } else {
                        qWarning() << "[BentoPack] Failed to decode auxiliary map image:" << fullPath;
                        auxFrames.append(QImage());
                    }
                } else {
                    auxFrames.append(QImage());
                }
            }
            if (anyLoaded) {
                outDoc.setAuxiliaryFrames(type, auxFrames);
            }
        }
    }

    return true;
}

bool ProjectManager::saveProjectToSessionDir(const SpriteDocument &doc,
                                            const QString &sessionDir,
                                            double zoomFactor,
                                            const QPointF &panOffset,
                                            QString *errorMsg)
{
    if (sessionDir.isEmpty()) {
        if (errorMsg) *errorMsg = QStringLiteral("Session directory path is empty.");
        return false;
    }

    QDir sDir(sessionDir);
    if (!sDir.exists()) {
        sDir.mkpath(sessionDir);
    }

    QString assetsDir = sDir.filePath(QStringLiteral("assets"));
    QDir().mkpath(assetsDir);

    // Save Atlas Image if present
    QString relativeAtlasPath;
    if (!doc.atlas().isNull()) {
        QImage atlasToSave = doc.atlas();

        // Safety check: if project uses tight polygon packing with overlapping boxes,
        // recomposite atlasToSave from clean frames so no historical hole from previous clobbers gets written to disk!
        // Use X-axis sweep-line (O(N log N) typical) instead of quadratic all-pairs scanning.
        bool hasOverlappingBoxes = false;
        const auto &boxes = doc.boxes();
        if (boxes.size() > 1) {
            QList<QRect> sortedRects;
            sortedRects.reserve(boxes.size());
            for (const SpriteBox &b : boxes) {
                if (b.rect.isValid() && !b.rect.isEmpty()) {
                    sortedRects.append(b.rect);
                }
            }
            std::sort(sortedRects.begin(), sortedRects.end(), [](const QRect &a, const QRect &b) {
                return a.left() < b.left();
            });
            for (int i = 0; i < sortedRects.size() && !hasOverlappingBoxes; ++i) {
                const QRect &ri = sortedRects.at(i);
                for (int j = i + 1; j < sortedRects.size(); ++j) {
                    const QRect &rj = sortedRects.at(j);
                    if (rj.left() > ri.right()) {
                        break;
                    }
                    if (ri.intersects(rj)) {
                        hasOverlappingBoxes = true;
                        break;
                    }
                }
            }
        }

        if (hasOverlappingBoxes && !doc.frames().isEmpty() && !atlasToSave.isNull()) {
            QImage cleanAtlas(atlasToSave.size(), QImage::Format_ARGB32_Premultiplied);
            cleanAtlas.fill(Qt::transparent);
            QPainter p(&cleanAtlas);
            p.setCompositionMode(QPainter::CompositionMode_SourceOver);
            for (int i = 0; i < doc.frames().size(); ++i) {
                if (i < doc.boxes().size() && !doc.box(i).rect.isEmpty()) {
                    QImage img = doc.polygonClippedFrame(i);
                    if (!img.isNull()) {
                        p.drawImage(doc.box(i).rect.topLeft(), img);
                    }
                }
            }
            p.end();
            atlasToSave = cleanAtlas.convertToFormat(QImage::Format_ARGB32);
        }

        bool canWriteWebp = QImageWriter::supportedImageFormats().contains("webp");
        if (canWriteWebp) {
            relativeAtlasPath = QStringLiteral("assets/atlas.webp");
            QString atlasFullPath = sDir.filePath(relativeAtlasPath);
            // Save WebP with high quality (quality 99 avoids Qt Windows VP8L decoder bug on opaque textures)
            if (!atlasToSave.save(atlasFullPath, "WEBP", 99)) {
                // If WebP saving failed, fallback to PNG
                qWarning() << "[BentoPack] WebP writer failed. Falling back to PNG for project atlas archive.";
                relativeAtlasPath = QStringLiteral("assets/atlas.png");
                atlasFullPath = sDir.filePath(relativeAtlasPath);
                if (!atlasToSave.save(atlasFullPath, "PNG")) {
                    if (errorMsg) *errorMsg = QStringLiteral("Failed to save atlas image to ") + atlasFullPath;
                    return false;
                }
            }
        } else {
            qWarning() << "[BentoPack] WebP image format plugin not found in Qt environment. Saving atlas as PNG fallback.";
            qWarning().noquote() << VramTextureCompressor::missingFormatHelp(QStringLiteral("webp"));
            relativeAtlasPath = QStringLiteral("assets/atlas.png");
            QString atlasFullPath = sDir.filePath(relativeAtlasPath);
            if (!atlasToSave.save(atlasFullPath, "PNG")) {
                if (errorMsg) *errorMsg = QStringLiteral("Failed to save atlas image to ") + atlasFullPath;
                return false;
            }
        }
    }

    // Save M21 auxiliary material maps as lossless PNGs under assets/material_maps/<type>/
    const QString matMapsRoot = sDir.filePath(QStringLiteral("assets/material_maps"));
    bool anyAuxMap = false;
    for (MaterialMapType type : kAuxiliaryMapTypes) {
        const QString key = materialMapKey(type);
        const QString mapDirPath = QDir(matMapsRoot).filePath(key);
        const QList<QImage> auxFrames = doc.auxiliaryFrames(type);
        if (auxFrames.isEmpty()) {
            if (QDir(mapDirPath).exists()) {
                QDir(mapDirPath).removeRecursively();
            }
            continue;
        }
        anyAuxMap = true;
        if (QDir(mapDirPath).exists()) {
            QDir(mapDirPath).removeRecursively();
        }
        QDir().mkpath(mapDirPath);
        for (int i = 0; i < auxFrames.size(); ++i) {
            if (auxFrames.at(i).isNull()) {
                continue;
            }
            const QString framePath = QDir(mapDirPath).filePath(QStringLiteral("frame_%1.png").arg(i));
            if (!auxFrames.at(i).save(framePath, "PNG")) {
                if (errorMsg) *errorMsg = QStringLiteral("Failed to save auxiliary map frame to ") + framePath;
                return false;
            }
        }
    }
    if (!anyAuxMap && QDir(matMapsRoot).exists()) {
        QDir(matMapsRoot).removeRecursively();
    }

    // Save frame cel images as external binary PNGs under assets/cels/ to keep project.json compact
    const QString celsDirPath = sDir.filePath(QStringLiteral("assets/cels"));
    if (QDir(celsDirPath).exists()) {
        QDir(celsDirPath).removeRecursively();
    }
    bool hasAnyCelImage = false;
    for (int f = 0; f < doc.frameCount(); ++f) {
        const auto &cels = doc.frameCels(f);
        for (int cIdx = 0; cIdx < cels.size(); ++cIdx) {
            const SpriteCel &cel = cels.at(cIdx);
            if (cel.image.isNull()) {
                continue;
            }
            if (!hasAnyCelImage) {
                QDir().mkpath(celsDirPath);
                hasAnyCelImage = true;
            }
            const QString celPath = QDir(celsDirPath).filePath(QStringLiteral("f%1_c%2.png").arg(f).arg(cIdx));
            if (!cel.image.save(celPath, "PNG")) {
                if (errorMsg) *errorMsg = QStringLiteral("Failed to save cel image to ") + celPath;
                return false;
            }
        }
    }

    // Serialize JSON (referencing external cel files)
    QByteArray jsonData = serializeDocumentToJson(doc, relativeAtlasPath, zoomFactor, panOffset, true);
    QString projectJsonPath = sDir.filePath(QStringLiteral("project.json"));
    QFile file(projectJsonPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        if (errorMsg) *errorMsg = QStringLiteral("Failed to write project.json to ") + projectJsonPath;
        return false;
    }

    file.write(jsonData);
    file.close();
    return true;
}

bool ProjectManager::loadProjectFromSessionDir(const QString &sessionDir,
                                              SpriteDocument &outDoc,
                                              double *outZoomFactor,
                                              QPointF *outPanOffset,
                                              QString *errorMsg)
{
    if (sessionDir.isEmpty() || !QDir(sessionDir).exists()) {
        if (errorMsg) *errorMsg = QStringLiteral("Session directory does not exist: ") + sessionDir;
        return false;
    }

    QString projectJsonPath = QDir(sessionDir).filePath(QStringLiteral("project.json"));
    QFile file(projectJsonPath);
    if (!file.open(QIODevice::ReadOnly)) {
        if (errorMsg) *errorMsg = QStringLiteral("Cannot open project.json in ") + sessionDir;
        return false;
    }

    QByteArray jsonData = file.readAll();
    file.close();

    return deserializeJsonToDocument(jsonData, outDoc, sessionDir, outZoomFactor, outPanOffset, errorMsg);
}
